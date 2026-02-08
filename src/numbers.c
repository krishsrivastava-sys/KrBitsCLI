/**
 * @file numbers.c
 * @brief Bit-level utilities for fixed-width integer and IEEE-754 operations.
 *
 * Provides helpers for width-constrained integer arithmetic, signed overflow
 * detection, and floating-point bit inspection.
 *
 * @note Assumes two’s-complement integers and IEEE-754 single-precision floats.
 */

#include <stdio.h>
#include <stdint.h>
#include "krbits.h"
/**
 * @brief Reinterpret a signed 32-bit integer as unsigned.
 *
 * Preserves the underlying bit pattern without performing
 * numerical conversion.
 *
 * @param num Signed 32-bit integer.
 * @return Unsigned integer with identical bit pattern.
 */
uint32_t reinterpret_signed(int32_t num) {
    return (uint32_t) num;
}
/**
 * @brief Reinterpret an unsigned 32-bit integer as signed.
 *
 * Preserves the underlying bit pattern without performing
 * numerical conversion.
 *
 * @param num Unsigned 32-bit integer.
 * @return Signed integer with identical bit pattern.
 *
 * @note Result interpretation depends on two’s-complement representation.
 */

int32_t reinterpret_unsigned(uint32_t num) {
    return (int32_t) num;
}
/**
 * @brief Compute the one's complement of a value within a fixed bit-width.
 *
 * Inverts the lowest `width` bits of the input value.
 * All higher bits are cleared.
 *
 * @param num   Unsigned input value.
 * @param width Number of active bits (1–32).
 *
 * @return One’s-complement value masked to `width` bits.
 *
 * @note Behavior is undefined if `width` is outside the range [1, 32].
 */

uint32_t ones_complement(uint32_t num, int width) {
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : (1U << width) - 1;
    uint32_t ones = (~num) & mask;
    return ones;
}
/**
 * @brief Compute the two’s complement of a value within a fixed bit-width.
 *
 * Defined as one’s complement plus one, with the result
 * masked to `width` bits.
 *
 * @param num   Unsigned input value.
 * @param width Number of active bits (1–32).
 *
 * @return Two’s-complement value masked to `width` bits.
 *
 * @note Behavior is undefined if `width` is outside the range [1, 32].
 */

uint32_t twos_complement(uint32_t num, int width) {
    num = ones_complement(num, width) + 1;
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : (1U << width) - 1;
    uint32_t twos = num & mask;
    return twos;
}
/**
 * @brief Perform fixed-width signed addition with overflow detection.
 *
 * Operands are treated as signed two’s-complement integers within
 * the specified bit-width. The operation is performed modulo 2^width.
 *
 * Signed overflow is detected when both operands have the same sign
 * and the result has a different sign.
 *
 * @param num1     First operand.
 * @param num2     Second operand.
 * @param width    Bit-width of the signed integer representation (1–32).
 * @param overflow Output flag set to 1 if signed overflow occurs.
 *
 * @return Result masked to `width` bits and returned as a signed integer.
 *
 * @note Behavior is undefined if `width` is outside the range [1, 32].
 */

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
}
/**
 * @brief Return the raw IEEE-754 bit pattern of a float.
 *
 * Extracts the object representation of a single-precision
 * floating-point value without numerical conversion.
 *
 * @param fp Single-precision floating-point value.
 * @return Unsigned 32-bit integer containing the raw bit pattern.
 *
 * @note Assumes IEEE-754 single-precision format.
 */

uint32_t reinterpret_float(float fp) {
    union {
        float f;
        uint32_t u;
    } v;
    v.f = fp;
    return v.u;
}
/**
 * @brief Decode and display IEEE-754 components of a float.
 *
 * Extracts the sign bit, exponent field, and mantissa from the
 * raw representation of a single-precision floating-point value
 * and prints their values and classification.
 *
 * @param fp Floating-point value to decode.
 *
 * @note Performs output as a side effect and does not return data.
 */

void decode_float(float fp) {
    uint32_t bits = reinterpret_float(fp);
    uint32_t sign = (bits >> 31) & 1;
    uint32_t exponent = (bits >> 23) & 0xFF;
    uint32_t mantissa = bits & 0x7FFFFF;
    printf("\nSign: %u", sign);
    printf("\nExponent: %u", exponent);
    printf("\nMantissa (binary): ");
    print_bits(mantissa, 23);
    printf("Class: ");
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
    printf("\n");
}