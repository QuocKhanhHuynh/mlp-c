#include <stdio.h>
#include <math.h>
#include "matrix.h"

void normalizeInput(double* sample, int n){
	int max = sample[0];
	for (int i = 1; i < n; i++){
		if (sample[i] > max){
			max = sample[i];
		}
	}
	for (int i = 0; i < n; i++){
		sample[i] -= max;
	}
}

struct Matrix* forwardSoftmax(struct Matrix * matrix){
	struct Matrix* newMatrix = createMatrix(matrix->rows, matrix->cols);
	for(int i = 0; i < newMatrix->rows; i++){
		normalizeInput(matrix->data[i], matrix->cols);
		double totalSoftmax = 0;
		for (int j = 0; j < matrix->cols; j++){
			totalSoftmax += exp(matrix->data[i][j]);
		}
		for (int j = 0; j < newMatrix->cols; j++){
			newMatrix->data[i][j] = exp(matrix->data[i][j]) / totalSoftmax;
		}
	}
	
	return newMatrix;
} 
