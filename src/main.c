/**
 * @file main.c
 * @brief Command-line inspection utilities for bit-level representations.
 *
 * Provides a CLI frontend for inspecting integers, floating-point values,
 * and simple expressions using fixed-width and IEEE-754 views.
 *
 * This file focuses on input parsing, dispatch, and formatted output.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "krbits.h"
/**
 * @brief Display one's and two's complement representations of a value.
 *
 * Computes and prints both one's and two's complement forms of the given
 * value within a specified bit-width, including their raw binary layouts.
 *
 * @param num   Unsigned input value.
 * @param width Bit-width used for complement computation and display.
 *
 * @note Performs output as a side effect and does not return data.
 */

void printtwosandonescomplement(uint32_t num, int width) {
    uint32_t ones = ones_complement(num, width);
    uint32_t twos = twos_complement(num, width);
    printf("[Ones' Complement: %d]\n", ones);
    printf("[Raw Bits:]\n");
    print_bits(ones, width);
    printf("[Twos' Complement: %d]\n", twos);
    printf("[Raw Bits:]\n");
    print_bits(twos, width);
}
/**
 * @brief Print command-line usage information.
 *
 * Displays supported invocation formats and exits expectations
 * for the inspection tool.
 *
 * @param prog Program name used in usage output.
 */

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage:\n"
        "  %s int   <value> [--width N]\n"
        "  %s uint  <value> [--width N]\n"
        "  %s float <value>\n"
        "  %s expr  \"<a> <op> <b>\" [--width N]\n"
        "\n"
        "Widths allowed: 8, 16, 32 (default: 32)\n",
        prog, prog, prog, prog
    );
}
/**
 * @brief Parse optional bit-width argument from command-line input.
 *
 * Accepts an optional "--width N" argument and validates supported
 * widths. Defaults to 32 bits if not provided.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 *
 * @return Parsed bit-width on success, or -1 on error.
 */

static int parse_width(int argc, char **argv) {
    int width = 32;

    if (argc == 5) {
        if (strcmp(argv[3], "--width") != 0)
            return -1;
        width = atoi(argv[4]);
        if (width != 8 && width != 16 && width != 32)
            return -1;
    } else if (argc != 3) {
        return -1;
    }

    return width;
}

/**
 * @brief Inspect, display and Evaluate results for various parameters.
 */
void inspect_signed_int(const char *arg, int width);
void inspect_unsigned_int(const char *arg, int width);
void inspect_float(const char *arg);
void inspect_expr(const char *expr, int width);


/**
 * @brief Entry point for the bit-inspection command-line tool.
 *
 * Parses command-line arguments, dispatches the requested inspection
 * mode, and handles basic validation and error reporting.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 *
 * @return Exit status (0 on success, non-zero on failure).
 */

int main(int argc, char **argv) {
    if(argc < 3) {
        usage(argv[0]);
        return 1;
    }
    const char *type  = argv[1];
    const char *value = argv[2];
    if(strcmp(type, "int") == 0) {
        int width = parse_width(argc, argv);
        if (width < 0) {
            usage(argv[0]);
            return 1;
        }
        inspect_signed_int(value, width);
    } else if(strcmp(type, "uint") == 0) {
        int width = parse_width(argc, argv);
        if (width < 0) {
            usage(argv[0]);
            return 1;
        }
        inspect_unsigned_int(value, width);
    } else if(strcmp(type, "float") == 0) {
        if (argc != 3) {
            usage(argv[0]);
            return 1;
        }
        inspect_float(value);
    } else if(strcmp(type, "expr") == 0) {
        int width = parse_width(argc, argv);
        if(width < 0) {
            usage(argv[0]);
            return 1;
        }
        inspect_expr(value, width);
    } else {
        fprintf(stderr, "Unknown type: %s\n", type);
        usage(argv[0]);
        return 1;
    }
    return 0;
};
/**
 * @brief Inspect a signed integer value.
 *
 * Displays signed and unsigned interpretations, raw bit representation,
 * one's and two's complement forms, and byte-level memory layout.
 *
 * @param arg   String representation of the integer.
 * @param width Bit-width used for bit-level views.
 *
 * @note Performs output as a side effect and does not return data.
 */

void inspect_signed_int(const char *arg, int width) {
    int32_t number = atoi(arg);
    uint32_t unumber = reinterpret_signed(number);
    printf("[PROVIDED NUMBER: %d]\n", number);
    printf("[Unsigned Value: %u]\n", unumber);
    printf("[Raw Bits (%d-bit view):]\n", width);
    print_bits(number, width);
    printtwosandonescomplement(number, width);
    printf("[Byte Table]:\n");
    dump_bytes(&number, sizeof(number));
}
/**
 * @brief Inspect an unsigned integer value.
 *
 * Displays unsigned and signed interpretations, raw bit representation,
 * one's and two's complement forms, and byte-level memory layout.
 *
 * @param arg   String representation of the integer.
 * @param width Bit-width used for bit-level views.
 *
 * @note Performs output as a side effect and does not return data.
 */

void inspect_unsigned_int(const char *arg, int width) {
    uint32_t number = (uint32_t)strtoul(arg, NULL, 10);
    int32_t snumber = reinterpret_unsigned(number);
    printf("[PROVIDED NUMBER: %u]\n", number);
    printf("[Signed Value: %d]\n", snumber);
    printf("[Raw Bits (%d-bit view):]\n", width);
    print_bits(number, width);
    printtwosandonescomplement(number, width);
    printf("[Byte Table]:\n");
    dump_bytes(&number, sizeof(number));
}
/**
 * @brief Inspect a floating-point value.
 *
 * Displays the raw IEEE-754 bit pattern, decoded components,
 * and byte-level memory layout of a single-precision float.
 *
 * @param arg String representation of the floating-point value.
 *
 * @note Performs output as a side effect and does not return data.
 */

void inspect_float(const char *arg) {
    // Convert to float
    float number = strtof(arg, NULL);
    printf("[PROVIDED NUMBER: %f]\n", number);
    printf("[Raw Bits (32-bit view):]\n");
    print_bits(*(uint32_t*)&number, 32);
    decode_float(number);
    printf("\n");
    printf("[Byte Table:]\n");
    dump_bytes(&number, sizeof(number));
}
/**
 * @brief Inspect and evaluate a simple arithmetic expression.
 *
 * Supports basic binary arithmetic on signed integers and displays
 * the result using a fixed-width bit-level view. Signed overflow
 * is reported for addition and subtraction operations.
 *
 * @param expr  Expression string in the form "<a> <op> <b>".
 * @param width Bit-width used for arithmetic and display.
 *
 * @note Performs output as a side effect and does not return data.
 */

void inspect_expr(const char *expr, int width) {
    char op;
    int a, b;
    if (sscanf(expr, "%d %c %d", &a, &op, &b) != 3) {
        fprintf(stderr, "Invalid expression format. Expected: \"<a> <op> <b>\"\n");
        return;
    }
    int result;
    int overflow = 0;
    switch (op) {
        case '+': result = signed_addition(a, b, width, &overflow); break;
        case '-': result = signed_addition(a, -b, width, &overflow); break;
        case '*': result = a * b; break; // No overflow handling for multiplication
        case '/': result = b != 0 ? a / b : 0; break; // No overflow handling for division
        default:
            fprintf(stderr, "Unsupported operator: %c\n", op);
            return;
    }
    printf("[EXPRESSION]: %d %c %d\n", a, op, b);
    printf("[RESULT]: %d\n", result);
    if(overflow) {
        printf("[WARNING]: Signed overflow occurred during addition!\n");
    }
    printf("[Raw Bits (%d-bit view):]\n", width);
    print_bits(result, width);
    printf("\n");
    printf("[Byte Table:]\n");
    dump_bytes(&result, sizeof(result));
}