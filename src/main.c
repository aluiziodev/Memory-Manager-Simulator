#define _GNU_SOURCE
#include "script.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

enum { CAPACITY = 64 * 1024 * 1024, BLOCKS = 128, ROUNDS = 6 };

static _Noreturn void fail(const char *message)
{
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static void system_error(const char *call)
{
    perror(call);
    exit(EXIT_FAILURE);
}

enum Phase { INITIAL, EXECUTION, TOTAL, PHASE_COUNT };
typedef struct {
    double ms[PHASE_COUNT];
} Measurement;

static struct timespec now(void)
{
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t))
        system_error("clock_gettime");
    return t;
}

static double elapsed_ms(struct timespec start, struct timespec end)
{
    return (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1e6;
}

static size_t huge_page_size(void)
{
    FILE *file = fopen("/sys/kernel/mm/transparent_hugepage/hpage_pmd_size", "r");
    if (!file)
        system_error("Leitura do tamanho de Transparent Huge Pages");
    size_t size;
    if (fscanf(file, "%zu", &size) != 1 || !size || size > SIZE_MAX / 4)
        fail("Tamanho de Huge Page incompatível com o processo.");
    fclose(file);
    return size;
}

static size_t huge_kib(unsigned char *arena, size_t mapped)
{
    FILE *file = fopen("/proc/self/smaps", "r");
    if (!file)
        system_error("Leitura de /proc/self/smaps");
    char line[512];
    unsigned long start, end;
    int found = 0;
    while (fgets(line, sizeof line, file)) {
        if (sscanf(line, "%lx-%lx", &start, &end) == 2) {
            found = start == (uintptr_t)arena && end - start == mapped;
        } else if (found) {
            size_t kb;
            if (sscanf(line, "AnonHugePages: %zu kB", &kb) == 1) {
                fclose(file);
                return kb;
            }
        }
    }
    fail("Não foi possível verificar as páginas da região em /proc/self/smaps.");
}

static int check_pages(unsigned char *arena, size_t mapped, int huge, int before, double *initial_ms)
{
    size_t expected = huge ? mapped / 1024 : 0;
    size_t actual = huge_kib(arena, mapped);
    if (before && huge && actual < expected) {
#ifdef MADV_COLLAPSE
        /* O retorno decisivo é a cobertura observada, inclusive em kernels antigos. */
        struct timespec promotion = now();
        (void)madvise(arena, mapped, MADV_COLLAPSE);
        *initial_ms += elapsed_ms(promotion, now());
        actual = huge_kib(arena, mapped);
#endif
        const struct timespec pause = {.tv_nsec = 250000000};
        for (int attempt = 0; actual < expected && attempt < 8; ++attempt) {
            struct timespec wait_start = now();
            nanosleep(&pause, NULL);
            *initial_ms += elapsed_ms(wait_start, now());
            actual = huge_kib(arena, mapped);
        }
    }
    if (actual != expected) {
        fprintf(stderr, "Modo %s, %s da carga: THP cobre %zu de %zu KiB (esperado %zu KiB).\n",
                huge ? "Huge Pages" : "normal", before ? "antes" : "depois",
                actual, mapped / 1024, expected);
        return 0;
    }
    return 1;
}

static void workload(Simulator *s)
{
    const size_t unit = s->capacity / BLOCKS;
    for (size_t i = 0; i < BLOCKS; ++i)
        if (!allocate_block(s, unit, FIRST))
            fail("Falha ao preencher a região.");
    for (size_t i = 0; i < BLOCKS; i += 2) {
        int released = i % 4 == 0 ? release_id(s, i + 1) : release_address(s, i * unit);
        if (!released)
            fail("Falha ao liberar bloco.");
    }
    if (allocate_block(s, unit + 1, FIRST))
        fail("Alocação inesperada em memória fragmentada.");
    for (size_t i = 0; i < BLOCKS / 2; ++i)
        if (!allocate_block(s, unit / 2 + i * 64, (Fit)(i % 4)))
            fail("Falha ao reutilizar os espaços livres.");
    compact(s, OPTIMAL);
    compact(s, HOLE_START);
    compact(s, HOLE_END);
}

static int measure(size_t capacity, size_t alignment, int huge, const Script *script,
                   uint64_t *digest, Measurement *sample)
{
    /* As guardas isolam a região para a leitura exata do seu registro em smaps. */
    if (capacity > SIZE_MAX - 3 * alignment)
        fail("Região grande demais para o processo.");
    size_t mapped = ((capacity + alignment - 1) / alignment) * alignment;
    size_t length = mapped + 2 * alignment;
    struct timespec setup_start = now();
    unsigned char *base = mmap(NULL, length, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (base == MAP_FAILED)
        system_error("mmap");
    unsigned char *arena = base + alignment - (uintptr_t)base % alignment;
    if (mprotect(arena, mapped, PROT_READ | PROT_WRITE))
        system_error("mprotect");
    if (madvise(arena, mapped, huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE))
        system_error("madvise");
    memset(arena, 0, mapped);

    size_t slots = script ? script->allocations : BLOCKS + 1;
    Block *blocks = calloc(slots ? slots : 1, sizeof *blocks);
    if (!blocks)
        system_error("calloc");
    Simulator s = {.arena = arena, .capacity = capacity, .slots = slots, .blocks = blocks};
    sample->ms[INITIAL] = elapsed_ms(setup_start, now());
    if (!check_pages(arena, mapped, huge, 1, &sample->ms[INITIAL])) {
        free(blocks);
        munmap(base, length);
        return 0;
    }
    struct timespec workload_start = now();
    if (script)
        *digest = execute_script(&s, script);
    else
        workload(&s);
    sample->ms[EXECUTION] = elapsed_ms(workload_start, now());
    sample->ms[TOTAL] = sample->ms[INITIAL] + sample->ms[EXECUTION];
    if (!check_pages(arena, mapped, huge, 0, NULL)) {
        free(blocks);
        munmap(base, length);
        return 0;
    }

    size_t offset = 0;
    if (!script && s.count != BLOCKS)
        fail("Quantidade final de blocos incorreta.");
    for (size_t i = 0; i < s.count; ++i) {
        Block b = blocks[i];
        if (b.start < offset || (!script && b.start != offset) || b.start > s.capacity ||
            !b.size || b.size > s.capacity - b.start)
            fail("Layout final inválido.");
        for (size_t j = 0; j < b.size; ++j)
            if (arena[b.start + j] != (unsigned char)b.id)
                fail("Conteúdo de bloco corrompido.");
        offset = b.start + b.size;
        *digest = *digest * 31 + b.id + b.start * 17 + b.size;
    }
    free(blocks);
    if (munmap(base, length))
        system_error("munmap");
    return 1;
}

static int compare_times(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv)
{
    Script script = {0};
    if (argc > 2) {
        fprintf(stderr, "Uso: %s [roteiro.cmd | -]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2) {
        FILE *input = strcmp(argv[1], "-") ? fopen(argv[1], "r") : stdin;
        if (!input)
            system_error(argv[1]);
        script = read_script(input);
        if (input != stdin)
            fclose(input);
    }
    size_t alignment = huge_page_size();
    Measurement times[2][ROUNDS];
    const Script *input = script.count ? &script : NULL;
    size_t capacity = input ? input->capacity : CAPACITY;
    int round = 0;
    while (round < ROUNDS) {
        int first = round % 2;
        uint64_t a = 0, b = 0;
        if (!measure(capacity, alignment, first, input, &a, &times[first][round]) ||
            !measure(capacity, alignment, 1 - first, input, &b, &times[1 - first][round])) {
            if (input || capacity / 2 < alignment || capacity / 2 < 2 * 1024 * 1024)
                fail("Comparação indisponível. Confira a política com "
                     "cat /sys/kernel/mm/transparent_hugepage/enabled.");
            capacity /= 2;
            fprintf(stderr, "Reiniciando todas as rodadas nos dois modos com %zu MiB.\n",
                    capacity / (1024 * 1024));
            round = 0;
            continue;
        }
        if (a != b)
            fail("Os modos produziram resultados diferentes.");
        ++round;
    }
    const char *labels[] = {"Inicial", "Execução", "Total"};
    printf("Arena: %zu bytes | %d rodadas por modo\n", capacity, ROUNDS);
    printf("Etapa       Normal (ms)    Huge Pages (ms)       Ganho\n");
    for (int phase = INITIAL; phase < PHASE_COUNT; ++phase) {
        double medians[2];
        for (int mode = 0; mode < 2; ++mode) {
            double values[ROUNDS];
            for (int i = 0; i < ROUNDS; ++i)
                values[i] = times[mode][i].ms[phase];
            qsort(values, ROUNDS, sizeof(double), compare_times);
            medians[mode] = (values[ROUNDS / 2 - 1] + values[ROUNDS / 2]) / 2;
        }
        printf("%-8s %14.6f %18.6f", labels[phase], medians[0], medians[1]);
        if (medians[0] > 0)
            printf(" %10.2f%%\n", 100.0 * (medians[0] - medians[1]) / medians[0]);
        else
            puts("   indefinido");
    }
    free(script.commands);
    return EXIT_SUCCESS;
}
