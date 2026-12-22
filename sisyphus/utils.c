#include "utils.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/time.h>

char *xstrdup(const char *src) {
  char *s2;
  size_t len;
  len = strlen(src);
  if (!(s2 = malloc(len + 1)))
    fprintf(stderr, "fatal error: out of memory");
  return memcpy(s2, src, len + 1);
}

uint64_t bswap64(uint64_t x) {
#if defined(__clang__) || defined(__GNUC__)
  return __builtin_bswap64(x);
#else
  uint64_t k1 = 0x00FF00FF00FF00FFULL;
  uint64_t k2 = 0x0000FFFF0000FFFFULL;
  x = ((x >> 8) & k1) | ((x & k1) << 8);
  x = ((x >> 16) & k2) | ((x & k2) << 16);
  x = (x >> 32) | (x << 32);
  return x;
#endif
}

uint64_t xorshift64() {
  // https://en.wikipedia.org/wiki/Xorshift
  // https://vigna.di.unimi.it/ftp/papers/xorshift.pdf
  static uint64_t x = 1ULL;
  x ^= x >> 12;
  x ^= x << 25;
  x ^= x >> 27;
  return x * 0x2545F4914F6CDD1DULL;
}

long gettimeinms() {
  struct timeval time;
  gettimeofday(&time, NULL);

  return time.tv_sec * 1000 + time.tv_usec / 1000;
}