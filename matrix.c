#include <stdio.h>
#include <stdlib.h> 
#include "matrix.h"

/*typedef double matrix_type;

struct Matrix {
    int rows;
    int cols;
    matrix_type **data;
};*/

struct Matrix* createMatrix(int rows, int cols){
	struct Matrix* matrix = (struct Matrix*) malloc(sizeof(struct Matrix));
	matrix->rows = rows;
	matrix->cols = cols;
	matrix->data = (matrix_type**) malloc(sizeof(matrix_type*) * rows);
	for(int i = 0; i < rows; i++){
		matrix->data[i] = (matrix_type*) malloc(sizeof(matrix_type) * cols);
		for (int j = 0; j < cols; j++){
			matrix->data[i][j] = 0;
			
		}
	}
	return matrix;
}

void printMatrix(struct Matrix* matrix){
	printf("\n");
	for (int i = 0; i < matrix->rows; i++){
		for (int j = 0; j < matrix->cols; j++){
			printf("%10.10f ", matrix->data[i][j]);
		}
		printf("\n");
	}
}

struct Matrix* dotMatrix(struct Matrix* a, struct Matrix* b){
	if (a->cols != b->rows){
		return NULL;
	}
	struct Matrix* newMatrix = (struct Matrix*) malloc(sizeof(struct Matrix));
	newMatrix->rows = a->rows;
	newMatrix->cols = b->cols;
	newMatrix->data = (matrix_type**) malloc(sizeof(matrix_type*) * newMatrix->rows);
	for (int ar = 0; ar < a->rows; ar++){
		newMatrix->data[ar] = (matrix_type*) malloc(sizeof(matrix_type) * newMatrix->cols);
		for (int bc = 0; bc < b->cols; bc++){
			matrix_type dotResult = 0.0;
			for (int cm = 0; cm < a->cols; cm++){
				dotResult += a->data[ar][cm] * b->data[cm][bc];
			} 
			newMatrix->data[ar][bc] = dotResult;
		}
	}
	return newMatrix;
}

struct Matrix* matrixT(struct Matrix* matrix){
	struct Matrix* newMatrix = (struct Matrix*) malloc(sizeof(struct Matrix));
	newMatrix->rows = matrix->cols;
	newMatrix->cols = matrix->rows;
	newMatrix->data = (matrix_type**) malloc(sizeof(matrix_type*) * newMatrix->rows);
	for(int i = 0; i < newMatrix->rows; i++){
		newMatrix->data[i] = (matrix_type*) malloc(sizeof(matrix_type) * newMatrix->cols);
		for(int j = 0; j < newMatrix->cols; j++){
			newMatrix->data[i][j] = matrix->data[j][i];
		}
	}
	return newMatrix;
}

matrix_type* meanMatrixWithDim(struct Matrix* matrix, int dim){
	if (dim != 0 && dim != 1){
		return NULL;
	}
	
	matrix_type* result = NULL;
	if (dim == 0){
		result = (matrix_type*) malloc(sizeof(matrix_type) * matrix->rows);
		for (int i = 0; i < matrix->rows; i++){
			matrix_type mean = 0;
			for (int j = 0; j < matrix->cols; j++){
				mean += matrix->data[i][j];
			}
			result[i] = mean;
		}	
	}
	else if(dim == 1){
		result = (matrix_type*) malloc(sizeof(matrix_type) * matrix->cols);
		for (int i = 0; i < matrix->cols; i++){
			matrix_type mean = 0;
			for (int j = 0; j < matrix->rows; j++){
				mean += matrix->data[j][i];
			}
			result[i] = mean;
		}	
	}
	
	return result;
	
}

struct Matrix* arrayToMatrix(matrix_type* arr, int cols){
	struct Matrix* newMatrix = createMatrix(1, cols);
	for (int i = 0; i < cols; i++){
		newMatrix->data[0][i] = arr[i];
	}
	
	return newMatrix;
}

/*int main(){
	struct Matrix* aMatrix = createMatrix(2,3);
	aMatrix->data[0][0] = 1;
	aMatrix->data[0][1] = 2;
	aMatrix->data[0][2] = 3;
	aMatrix->data[1][0] = 4;
	aMatrix->data[1][1] = 5;
	aMatrix->data[1][2] = 6;
	
	struct Matrix* bMatrix = createMatrix(3,4);
	bMatrix->data[0][0] = 7;
	bMatrix->data[0][1] = 8;
	bMatrix->data[0][2] = 9;
	bMatrix->data[0][3] = 10;
	bMatrix->data[1][0] = 11;
	bMatrix->data[1][1] = 12;
	bMatrix->data[1][2] = 13;
	bMatrix->data[1][3] = 14;
	bMatrix->data[2][0] = 15;
	bMatrix->data[2][1] = 16;
	bMatrix->data[2][2] = 17;
	bMatrix->data[2][3] = 18;
	
	struct Matrix* newMatrix = dotMatrix(aMatrix, bMatrix);
	printMatrix(newMatrix);
	struct Matrix* newMatrixT = matrixT(newMatrix);
	printMatrix(newMatrixT);
	return 0;
}*/
