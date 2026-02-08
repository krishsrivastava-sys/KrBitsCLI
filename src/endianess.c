#include <stdio.h>
#include "krbits.h"
#include <stdint.h>

/**
 * @brief Dump the byte-level representation of a memory region.
 *
 * Displays each byte of the given memory region as a table containing:
 *  - Byte offset
 *  - Hexadecimal value
 *  - Binary representation
 *
 * Also reports the machine's byte order (endianness).
 *
 * @param ptr  Pointer to the memory region.
 * @param size Number of bytes to display.
 *
 * @note Bytes are printed in increasing memory address order.
 * @note Performs output as a side effect and does not return data.
 */
void dump_bytes(void *ptr, int size) {
    unsigned char *byte = (unsigned char *) ptr;
    uint16_t endian_test = 0x0102;
    unsigned char *e = (unsigned char *)&endian_test;
    if(e[0] == 0x02) {
        printf("[Endianness]: Little Endian\n");
    } else if(e[0] == 0x01) {
        printf("[Endianness]: Big Endian\n");
    }
    else {
        printf("[Endianness]: Unknown\n");
    }
    printf("OFFSET | HEX  | BINARY\n");
    printf("-------+------+----------------\n");
    for(int i = 0; i < size; i++) {
        printf("%6d | 0x%02X | ", i, byte[i]);
        print_bits(byte[i], 8);
    }
}