#ifndef SCRIPT_H
#define SCRIPT_H
#include "simulator.h"
#include <stdio.h>

typedef enum { INIT, ALLOC, FREE_ID, FREE_ADDR, DEFRAG, SHOW, STATS } Operation;
typedef struct {
    Operation op;
    uint64_t value;
    int option;
} Command;
typedef struct {
    Command *commands;
    size_t count, capacity, allocations;
} Script;

Script read_script(FILE *input);
uint64_t execute_script(Simulator *s, const Script *script);
#endif
