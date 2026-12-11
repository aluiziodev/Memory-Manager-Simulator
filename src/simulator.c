#include "simulator.h"
#include <string.h>

uint64_t allocate_block(Simulator *s, size_t size, Fit fit)
{
    if (!size || s->count == s->slots || s->last_id == UINT64_MAX)
        return 0;

    size_t chosen = SIZE_MAX, chosen_size = 0, address = 0, start = 0;
    for (size_t i = 0; i <= s->count; ++i) {
        size_t end = i == s->count ? s->capacity : s->blocks[i].start;
        size_t gap = end - start;
        if (gap >= size) {
            int next_candidate = fit == NEXT && end > s->cursor;
            if (chosen == SIZE_MAX || next_candidate ||
                (fit == BEST && gap < chosen_size) || (fit == WORST && gap > chosen_size)) {
                chosen = i;
                chosen_size = gap;
                address = start;
            }
            if (fit == FIRST || next_candidate)
                break;
        }
        if (i < s->count)
            start = end + s->blocks[i].size;
    }
    if (chosen == SIZE_MAX)
        return 0;
    Block *slot = &s->blocks[chosen];
    memmove(slot + 1, slot, (s->count - chosen) * sizeof *slot);
    *slot = (Block){address, size, ++s->last_id};
    ++s->count;
    s->cursor = address + size;
    memset(s->arena + address, (unsigned char)slot->id, size);
    return slot->id;
}

static int remove_block(Simulator *s, size_t i)
{
    --s->count;
    memmove(s->blocks + i, s->blocks + i + 1, (s->count - i) * sizeof(Block));
    return 1;
}

int release_id(Simulator *s, uint64_t id)
{
    for (size_t i = 0; i < s->count; ++i)
        if (s->blocks[i].id == id)
            return remove_block(s, i);
    return 0;
}

int release_address(Simulator *s, size_t address)
{
    for (size_t i = 0; i < s->count; ++i)
        if (s->blocks[i].start == address)
            return remove_block(s, i);
    return 0;
}

static void move_block(Simulator *s, Block *b, size_t target)
{
    if (b->start != target) {
        memmove(s->arena + target, s->arena + b->start, b->size);
        b->start = target;
    }
}

void compact(Simulator *s, Defrag mode)
{
    size_t used = 0;
    for (size_t i = 0; i < s->count; ++i)
        used += s->blocks[i].size;
    size_t gap = s->capacity - used;
    size_t cut = mode == HOLE_END ? s->count : 0;

    if (mode == OPTIMAL) {
        /* Inicialmente todos vão para o fim. Cada corte transfere um bloco
           para o grupo da esquerda. Em empate vence o maior corte. */
        size_t offset = 0, cost = 0;
        for (size_t i = 0; i < s->count; ++i) {
            Block b = s->blocks[i];
            if (b.start != offset + gap)
                cost += b.size;
            offset += b.size;
        }
        size_t best = cost;
        offset = 0;
        for (size_t i = 0; i < s->count; ++i) {
            Block b = s->blocks[i];
            if (b.start != offset + gap)
                cost -= b.size;
            if (b.start != offset)
                cost += b.size;
            if (cost <= best) {
                best = cost;
                cut = i + 1;
            }
            offset += b.size;
        }
    }
    /* Cada grupo é movido na direção que preserva as fontes ainda em uso. */
    size_t left = 0, right = s->capacity;
    for (size_t i = 0; i < cut; ++i) {
        move_block(s, &s->blocks[i], left);
        left += s->blocks[i].size;
    }
    for (size_t i = s->count; i > cut; --i) {
        Block *b = &s->blocks[i - 1];
        right -= b->size;
        move_block(s, b, right);
    }
    s->cursor = 0;
}
