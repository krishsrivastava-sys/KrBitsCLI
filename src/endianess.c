#include <stdio.h>
#include "krbits.h"
#include <stdint.h>

void dump_bytes(void *ptr, int size) {
    unsigned char *byte = (unsigned char *) ptr;// We have to print every single byte upto the size;
    // Since a char is worth 1 byte, we cast ptr to char.
    for(int i = 0; i < size; i++) {
        printf("%d %02X ", i, byte[i]);// We can use pointers like arrays
        print_bits(byte[i], 8);
        printf("\n");
    }
}