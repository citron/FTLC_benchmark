// Appels récursifs, inlining et arithmétique entière.
#include <stdio.h>
#include <stdint.h>

static uint64_t fib(uint32_t n) {
  if (n < 2) return n;
  return fib(n - 1) + fib(n - 2);
}

int main(void) {
  uint64_t acc = 0;
  for (uint32_t i = 0; i < 5; i++) acc += fib(26 + i);
  printf("fib=%llu\n", (unsigned long long)acc);
  return 0;
}
