#include <stdio.h>
#include <stdlib.h>

void swap(int *x, int *y) {
  *x = *x ^ *y;
  *y = *x ^ *y;
  *x = *x ^ *y;
}

int main() {
  int n;
  scanf("%d", &n);

  int *arr = malloc(n * sizeof(int));
  int *start = arr, *end = arr + n - 1;

  while (start <= end)
    scanf("%d", start++);

  start = arr;
  while (start < end) {
    swap(start, end);
    start++;
    end--;
  }

  printf("\n");
  start = arr;
  end = arr + n;
  while (start < end)
    printf("%d\n", *start++);

  free(arr);
  return 0;
}
