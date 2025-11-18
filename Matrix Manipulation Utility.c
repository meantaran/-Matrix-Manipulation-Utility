#include <stdio.h>
#include <stdlib.h>

// ---------- Function prototypes ----------
void inputMatrix(int *mat, int rows, int cols, const char *name);
void printMatrix(int *mat, int rows, int cols, const char *name);
void addMatrices(int *A, int *B, int *C, int rows, int cols);
void multiplyMatrices(int *A, int *B, int *C,
                      int r1, int c1, int r2, int c2);

int main() {
    int r1, c1, r2, c2;
    int *A, *B, *C_add, *C_mul;
    int i;

    printf("===== Matrix Manipulation Utility =====\n");

    // Input dimensions
    printf("Enter rows and columns of Matrix A: ");
    scanf("%d %d", &r1, &c1);

    printf("Enter rows and columns of Matrix B: ");
    scanf("%d %d", &r2, &c2);

    // Dynamic allocation for A and B
    A = (int *)malloc(r1 * c1 * sizeof(int));
    B = (int *)malloc(r2 * c2 * sizeof(int));

    if (A == NULL || B == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Input elements
    inputMatrix(A, r1, c1, "A");
    inputMatrix(B, r2, c2, "B");

    printMatrix(A, r1, c1, "A");
    printMatrix(B, r2, c2, "B");

    // ---------- Matrix Addition ----------
    if (r1 == r2 && c1 == c2) {
        C_add = (int *)malloc(r1 * c1 * sizeof(int));
        if (C_add == NULL) {
            printf("Memory allocation failed for addition result!\n");
            free(A);
            free(B);
            return 1;
        }

        addMatrices(A, B, C_add, r1, c1);
        printMatrix(C_add, r1, c1, "A + B");
        free(C_add);
    } else {
        printf("\nMatrix Addition not possible (dimensions must be same).\n");
    }

    // ---------- Matrix Multiplication ----------
    if (c1 == r2) {
        C_mul = (int *)malloc(r1 * c2 * sizeof(int));
        if (C_mul == NULL) {
            printf("Memory allocation failed for multiplication result!\n");
            free(A);
            free(B);
            return 1;
        }

        multiplyMatrices(A, B, C_mul, r1, c1, r2, c2);
        printMatrix(C_mul, r1, c2, "A x B");
        free(C_mul);
    } else {
        printf("\nMatrix Multiplication not possible (c1 must equal r2).\n");
    }

    // Free original matrices
    free(A);
    free(B);

    return 0;
}

// ----------- Function definitions ------------

// Take matrix input
void inputMatrix(int *mat, int rows, int cols, const char *name) {
    int i, j;
    printf("\nEnter elements of Matrix %s (%d x %d):\n", name, rows, cols);

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%s[%d][%d] = ", name, i, j);
            scanf("%d", (mat + i * cols + j));
        }
    }
}

// Print matrix
void printMatrix(int *mat, int rows, int cols, const char *name) {
    int i, j;
    printf("\nMatrix %s (%d x %d):\n", name, rows, cols);

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%4d ", *(mat + i * cols + j));
        }
        printf("\n");
    }
}

// Matrix addition: C = A + B
void addMatrices(int *A, int *B, int *C, int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            *(C + i * cols + j) =
                *(A + i * cols + j) + *(B + i * cols + j);
        }
    }
}

// Matrix multiplication: C = A x B
void multiplyMatrices(int *A, int *B, int *C,
                      int r1, int c1, int r2, int c2) {
    int i, j, k;
    int sum;

    // Initialize result matrix to 0
    for (i = 0; i < r1; i++) {
        for (j = 0; j < c2; j++) {
            *(C + i * c2 + j) = 0;
        }
    }

    for (i = 0; i < r1; i++) {
        for (j = 0; j < c2; j++) {
            sum = 0;
            for (k = 0; k < c1; k++) {
                sum += (*(A + i * c1 + k)) * (*(B + k * c2 + j));
            }
            *(C + i * c2 + j) = sum;
        }
    }
}

