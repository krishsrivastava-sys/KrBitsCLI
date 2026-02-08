#ifndef KRBITS_H
#define KRBITS_H

#include <stdint.h>
/* Bit-level inspection and fixed-width arithmetic utilities.
 * Assumes two’s-complement integers and IEEE-754 single-precision floats.
 */
void print_bits(uint32_t value, int width);
void dump_bytes(void *ptr, int size);
void decode_float(float fp);
uint32_t reinterpret_signed(int32_t num);
int32_t reinterpret_unsigned(uint32_t num);
uint32_t ones_complement(uint32_t num, int width);
uint32_t twos_complement(uint32_t x, int width);
int signed_addition(int num1, int num2, int width, int *overflow);
#endif