// Parcours mémoire et boucles imbriquées : crible d'Ératosthène.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define N 5000000

int main(void) {
  unsigned char *is_prime = calloc(N + 1, 1);
  if (!is_prime) return 1;
  for (uint32_t i = 2; (uint64_t)i * i <= N; i++) {
    if (!is_prime[i]) {
      for (uint64_t j = (uint64_t)i * i; j <= N; j += i) is_prime[j] = 1;
    }
  }
  uint64_t sum = 0, count = 0;
  for (uint32_t i = 2; i <= N; i++) {
    if (!is_prime[i]) { sum += i; count++; }
  }
  printf("primes=%llu sum=%llu\n",
         (unsigned long long)count, (unsigned long long)sum);
  free(is_prime);
  return 0;
}
