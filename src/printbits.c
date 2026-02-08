#include <stdio.h>
#include "krbits.h"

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