#include <stdio.h>
#include "krbits.h"
#include <stdint.h>


uint32_t reinterpret_signed(int32_t num) {
    // By Default the integer is 32 bits, but using this is still safer.
    return (uint32_t) num;
}

uint32_t ones_complement(uint32_t num, int width) {
    
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : (1U << width) - 1;// Ex: 0000 0001, width = 5, then:- 0001 0000, after -1, we get:- 0000 1111
    uint32_t ones = (~num) & mask;// Say we have a number 0101 0101, we wanna find 1's complement upto the width specified, so we flip the bits like in 1's complement, and then mask using & operator!
    
    return ones;
}

uint32_t twos_complement(uint32_t num, int width) {
    // For finding two's complement, we first take the one's complement;
    num = ones_complement(num, width) + 1;

    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : (1U << width) - 1;// Same mask for it;
    uint32_t twos = num & mask;
    
    return twos;
}

int signed_addition(int num1, int num2, int width, int *overflow) {
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : ((1U << width) - 1);

    uint32_t a = (uint32_t) num1 & mask;
    uint32_t b = (uint32_t) num2 & mask;

    uint32_t sum = (a + b) & mask;

    uint32_t sign1 = (a >> (width - 1)) & 1;
    uint32_t sign2 = (b >> (width - 1)) & 1;
    uint32_t sign3 = (sum >> (width - 1)) & 1;

    *overflow = (sign1 == sign2) && (sign1 != sign3);

    return (int32_t)sum;
    // Number ko sign bit that shift kiya aur fir and kiya. agar 1 hui toh 1 hoga, agar 0 hui toh zero hoga sign.
}

/*
31           23           0
[ sign | exponent | mantissa ]
  1       8            23
*/
uint32_t reinterpret_float(float fp) {
    union {
        float f;// Convert float to...
        uint32_t u;// Unsigned integer!
    } v;
    v.f = fp;// Enter the bits.
    return v.u;// Reinterpret.
}

void decode_float(float fp) {
    uint32_t bits = reinterpret_float(fp);
    uint32_t sign = (bits >> 31) & 1;
    uint32_t exponent = (bits >> 23) & 0xFF;
    uint32_t mantissa = bits & 0x7FFFFF;

    printf("Raw bits: ");
    print_bits(bits, 32);
    printf("\nSign: %u", sign);
    printf("\nExponent: %u", exponent);
    printf("\nMantissa (binary): ");
    print_bits(mantissa, 23);
    printf("\nClass: ");
    if(exponent == 0) {
        if(mantissa == 0) {
            printf("Zero");
        } else {
            printf("Subnormal");
        }
    } else if(exponent == 255) {
        if(mantissa == 0) {
            printf("Infinity");
        } else {
            printf("NaN");
        }
    } else {
        printf("Normal");
    }
}
