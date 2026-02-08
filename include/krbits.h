#ifndef KRBITS_H
#define KRBITS_H

#include <stdint.h>

void print_bits(uint32_t value, int width);
void dump_bytes(void *ptr, int size);
uint32_t reinterpret_signed(int32_t num);
uint32_t ones_complement(uint32_t num, int width);
uint32_t twos_complement(uint32_t x, int width);
#endif
