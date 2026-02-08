/**
 * @file printbits.c
 * @brief Output helpers for bit-level visualization.
 *
 * Provides utility functions for displaying fixed-width
 * binary representations of integer values.
 */
#include <stdio.h>
#include "krbits.h"

/**
 * @brief Print the binary representation of a value with fixed width.
 *
 * Outputs the binary form of `value` using exactly `width` bits,
 * starting from the most significant bit and grouping bits
 * in bytes for readability.
 *
 * @param value Unsigned integer value to display.
 * @param width Number of bits to print (must be positive).
 *
 * @note Bits beyond `width` are ignored.
 * @note Performs output as a side effect and does not return data.
 */

void print_bits(uint32_t value, int width) {
    for(int i = width - 1; i >= 0; i--) {
        // We are going from MSB to LSB
        printf("%d", ((value >> i) & 1) ? 1 : 0);
        if(i % 8 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}