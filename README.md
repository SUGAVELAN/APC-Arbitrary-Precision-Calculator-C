# Arbitrary Precision Calculator (APC)

This project implements an **Arbitrary Precision Calculator** in C using
**Doubly Linked Lists**, without using any built-in big integer libraries.

## Features
- Supports very large integers
- Addition, Subtraction, Multiplication, Division, Modulus
- Handles leading zeros
- Input validation for operands and operators
- Division by zero protection
- Optimized multiplication for zero operands

## Technologies Used
- C Programming
- Doubly Linked List
- Linux CLI

## Usage
```bash
gcc *.c
./a.out <operand1> <operator> <operand2>

## Example
./a.out 12345678901234567890 x 9
./a.out 1000 - 1
./a.out 11 x 01

## Author

SUGAVELAN G
