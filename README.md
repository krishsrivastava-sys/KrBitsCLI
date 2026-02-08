# KrBitsCLI
**KrBitsCLI** is a C-based command-line tool for inspecting and understanding how integers and floating-point values are actually represented in memory.

It exposes bit-level representation, two's complement behavior, endianness, and IEEE-754 float layout with the goal of making CPU behavior explicit, not abstract.

## Why KrBitsCLI Exists

High-level languages and abstractions often hide the realities of how data is stored and manipulated at the machine level. Concepts like signedness, bit width, overflow, and endianness are frequently treated as implementation details, until they cause subtle bugs or undefined behavior.

KrBitsCLI was built to make these details observable.

Instead of relying on diagrams or mental models, the tool shows exactly how values are represented in bits and bytes, how different interpretations change meaning, and how the CPU actually "sees" integers and floating-point numbers.

## Features

- Inspect signed and unsigned integers with configurable bit widths (8, 16, 32)
- Visualize two’s complement and one’s complement representations
- Reinterpret signed values as unsigned (and vice versa) without changing bit patterns
- Display byte-level memory layout and system endianness
- Decode IEEE-754 single-precision floating-point values
- Evaluate simple arithmetic expressions with width-bounded behavior and overflow detection

## Example Usage

Inspect a signed integer using a 16-bit view:

```bash
$ ./bitwise int 10 --width 16

[PROVIDED NUMBER: 10]
[Unsigned Value: 10]
[Raw Bits (16-bit view):]
00000000 00001010

[Byte Table]:
[Endianness]: Little Endian
OFFSET | HEX  | BINARY
-------+------+----------------
     0 | 0x0A | 00001010
     1 | 0x00 | 00000000
     2 | 0x00 | 00000000
     3 | 0x00 | 00000000
```

## Design Principles

KrBitsCLI is intentionally designed as a low-level inspection tool rather than a calculator or teaching abstraction. Its implementation is guided by the following principles:

- **Fixed word size awareness**  
  The tool assumes a maximum word size of 32 bits to make binary representation and truncation effects explicit, rather than hiding them behind wider machine word sizes.
- **Binary over abstraction**  
  All operations are grounded in explicit binary representation. Values are displayed as bits and bytes before interpretation to encourage direct observation of low-level behavior.
- **Explicit interpretation**  
  Signedness, bit width, and numeric meaning are treated as deliberate choices, not implicit properties. Reinterpretation is always explicit and visible.
- **Separation of representation and storage**
  Bit patterns and in-memory byte layout are presented as distinct concepts to highlight endianness and representation differences.
- **No reliance on undefined behavior**  
  All operations are implemented using well-defined C behavior, avoiding compiler- or architecture-dependent assumptions.

## Building the project
KrBitsCLI is written in standard C and is built using a simple Makefile.
```
make
```
this produces a `./bitwise` executable file.
To clear the `.o` object files, simply run:
```
make clean
```
