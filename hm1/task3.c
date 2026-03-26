#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    int *matrix = malloc(n * m * sizeof(int));
    if (!matrix) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < n * m; i++) {
        scanf("%d", &matrix[i]);
    }

    int *transposed = malloc(m * n * sizeof(int));
    if (!transposed) {
        printf("Memory allocation failed!\n");
        free(matrix);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            transposed[j * n + i] = matrix[i * m + j];
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", transposed[i * n + j]);
        }
        printf("\n");
    }

    free(matrix);
    free(transposed);
    return 0;
}
