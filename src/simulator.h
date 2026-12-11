#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <stddef.h>
#include <stdint.h>

typedef enum { FIRST, BEST, WORST, NEXT } Fit;
typedef enum { HOLE_START, HOLE_END, OPTIMAL } Defrag;

typedef struct {
    size_t start, size;
    uint64_t id;
} Block;

/* A lista contém os blocos ativos em ordem de endereço. Os intervalos são livres. */
typedef struct {
    unsigned char *arena;
    size_t capacity, cursor, count, slots;
    uint64_t last_id;
    Block *blocks;
} Simulator;

uint64_t allocate_block(Simulator *s, size_t size, Fit fit);
int release_id(Simulator *s, uint64_t id);
int release_address(Simulator *s, size_t address);
void compact(Simulator *s, Defrag mode);

#endif
