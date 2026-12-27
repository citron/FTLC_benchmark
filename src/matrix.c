// Calcul flottant dense : produit de matrices carrées.
#include <stdio.h>

#define SIZE 160

static double a[SIZE][SIZE], b[SIZE][SIZE], c[SIZE][SIZE];

int main(void) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      a[i][j] = (double)((i + 1) * (j + 2) % 97) / 97.0;
      b[i][j] = (double)((i * 3 + j + 1) % 89) / 89.0;
    }
  }
  for (int i = 0; i < SIZE; i++) {
    for (int k = 0; k < SIZE; k++) {
      double aik = a[i][k];
      for (int j = 0; j < SIZE; j++) c[i][j] += aik * b[k][j];
    }
  }
  double sum = 0.0;
  for (int i = 0; i < SIZE; i++)
    for (int j = 0; j < SIZE; j++) sum += c[i][j];
  printf("mat=%.6f\n", sum);
  return 0;
}
