#include "script.h"
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

/* O CTest passa os blocos esperados em ordem de endereço, como id:início:tamanho. */
int main(int argc, char **argv)
{
    if (argc < 2)
        return 1;
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror(argv[1]);
        return 1;
    }
    Script script = read_script(file);
    fclose(file);
    Simulator s = {.slots = script.allocations};
    s.arena = malloc(script.capacity);
    s.blocks = calloc(s.slots ? s.slots : 1, sizeof *s.blocks);
    if (!s.arena || !s.blocks)
        return 1;
    execute_script(&s, &script);
    size_t count = (size_t)(argc - 2);
    int ok = s.count == count;
    if (!ok)
        fprintf(stderr, "%s: esperados %zu blocos, encontrados %zu\n", argv[1], count, s.count);
    for (size_t j = 0; ok && j < count; ++j) {
        Block b = s.blocks[j];
        char actual[80];
        snprintf(actual, sizeof actual, "%" PRIu64 ":%zu:%zu", b.id, b.start, b.size);
        if (strcmp(actual, argv[j + 2]) != 0) {
            fprintf(stderr, "%s: esperado %s, encontrado %s\n", argv[1], argv[j + 2], actual);
            ok = 0;
        }
    }
    free(s.arena);
    free(s.blocks);
    free(script.commands);
    return !ok;
}
