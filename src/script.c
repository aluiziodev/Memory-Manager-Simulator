#define _POSIX_C_SOURCE 200809L
#include "script.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

static int number(const char *text, uint64_t minimum, uint64_t maximum, uint64_t *value)
{
    if (!text || *text < '0' || *text > '9')
        return 0;
    char *end;
    errno = 0;
    unsigned long long n = strtoull(text, &end, 10);
    if (errno || *end || n < minimum || n > maximum)
        return 0;
    *value = n;
    return 1;
}

static int parse(char *name, char *arg, char *option, Command *c)
{
    static const char *const names[] = {"init","alloc","freeid","freeaddr","defrag","show","stats"};
    for (int i = INIT; i <= STATS; ++i) {
        if (strcasecmp(name, names[i]) == 0) {
            c->op = (Operation)i;
            break;
        }
        if (i == STATS)
            return 0;
    }
    if (c->op == SHOW || c->op == STATS)
        return !arg;
    if (!arg || (c->op != ALLOC && option))
        return 0;
    if (c->op != DEFRAG && !number(arg, c->op != FREE_ADDR,
                                     c->op == FREE_ID ? UINT64_MAX : INT_MAX, &c->value))
        return 0;
    if (c->op == DEFRAG || c->op == ALLOC) {
        static const char *const fits[] = {"first","best","worst","next"};
        static const char *const modes[] = {"init","end","opt"};
        const char *token = c->op == ALLOC ? option : arg;
        if (!token)
            return 0;
        for (int i = 0; i < (c->op == ALLOC ? 4 : 3); ++i)
            if (!strcasecmp(token, c->op == ALLOC ? fits[i] : modes[i])) {
                c->option = i;
                return 1;
            }
        return 0;
    }
    return 1;
}

Script read_script(FILE *input)
{
    Script script = {0};
    char *line = NULL;
    size_t length = 0, slots = 0, line_number = 0;
    const char *spaces = " \t\r\n\v\f";
    while (getline(&line, &length, input) >= 0) {
        ++line_number;
        char *name = strtok(line, spaces);
        if (!name || *name == '#')
            continue;
        char *arg = strtok(NULL, spaces);
        char *option = strtok(NULL, spaces);
        Command command = {0};
        if (strtok(NULL, spaces) || !parse(name, arg, option, &command) ||
            (!script.count && command.op != INIT)) {
            fprintf(stderr, "Roteiro inválido na linha %zu. Inicie com init e confira os argumentos.\n", line_number);
            exit(EXIT_FAILURE);
        }
        if (script.count == slots) {
            if (slots > SIZE_MAX / 2 / sizeof(Command))
                exit(EXIT_FAILURE);
            slots = slots ? slots * 2 : 32;
            Command *buffer = realloc(script.commands, slots * sizeof *buffer);
            if (!buffer) {
                perror("realloc");
                exit(EXIT_FAILURE);
            }
            script.commands = buffer;
        }
        script.commands[script.count++] = command;
        if (command.op == INIT && command.value > script.capacity)
            script.capacity = command.value;
        if (command.op == ALLOC)
            ++script.allocations;
    }
    free(line);
    if (!feof(input) || ferror(input) || !script.count) {
        fprintf(stderr, "Roteiro vazio ou falha de leitura.\n");
        exit(EXIT_FAILURE);
    }
    return script;
}

uint64_t execute_script(Simulator *s, const Script *script)
{
    uint64_t digest = 0;
    for (size_t i = 0; i < script->count; ++i) {
        Command c = script->commands[i];
        uint64_t result = 0;
        switch (c.op) {
        case INIT:
            s->capacity = c.value;
            s->count = s->cursor = s->last_id = 0;
            break;
        case ALLOC: result = allocate_block(s, c.value, (Fit)c.option); break;
        case FREE_ID: result = release_id(s, c.value); break;
        case FREE_ADDR: result = release_address(s, c.value); break;
        case DEFRAG: compact(s, (Defrag)c.option); break;
        case SHOW:
        case STATS: {
            size_t end = 0, used = 0, holes = 0, largest = 0;
            for (size_t j = 0; j <= s->count; ++j) {
                size_t next = j == s->count ? s->capacity : s->blocks[j].start;
                size_t gap = next - end;
                holes += gap > 0;
                if (gap > largest)
                    largest = gap;
                if (j < s->count) {
                    Block b = s->blocks[j];
                    used += b.size;
                    end = b.start + b.size;
                    if (c.op == SHOW)
                        result = result * 31 + b.start + b.size * 17 + b.id;
                }
            }
            result += used + 31 * holes + 97 * largest;
            break;
        }
        }
        digest = digest * 31 + result;
    }
    return digest;
}
