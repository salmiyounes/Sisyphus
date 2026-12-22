#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// String duplication function
char *xstrdup(const char *src);

// Reverses the byte order of a 64-bit value
uint64_t bswap64(uint64_t x);

// Random number generator using xorshift algorithm
uint64_t xorshift64();

// Get the current time in milliseconds
long gettimeinms();

#endif