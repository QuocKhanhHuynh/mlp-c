#ifndef MATRIX_H
#define MATRIX_H

typedef double matrix_type;

struct Matrix {
    int rows;
    int cols;
    matrix_type **data;
};

struct Matrix* createMatrix(int rows, int cols);
void printMatrix(struct Matrix* matrix);
struct Matrix* dotMatrix(struct Matrix* a, struct Matrix* b);
struct Matrix* matrixT(struct Matrix* matrix);
matrix_type* meanMatrixWithDim(struct Matrix* matrix, int dim);
struct Matrix* arrayToMatrix(matrix_type * arr, int cols);

#endif
