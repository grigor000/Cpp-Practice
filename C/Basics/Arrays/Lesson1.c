
#include <stdio.h>

void CreateMatrix(int matrix[], int a, int b) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            scanf("%d", &matrix[i * b + j]);
        }
    }
}

void SetMatrixSize(int* a, int* b) {
    scanf("%d %d", a, b);
}

void PrintMatrix(int matrix[], int a, int b) {
    int sum = 0;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            if (i == j) sum += matrix[i * b + j]; 
        }
    }
    printf("%d \n", sum);
}

int main() {
    int a, b;

    SetMatrixSize(&a, &b);

    int matrix[a][b];

    CreateMatrix(&matrix[0][0], a, b);

    PrintMatrix(&matrix[0][0], a, b);

    return 0;
}
