#include <stdio.h>
#include <math.h>
#include "matrix.h"
#include "softmax.h"
#include <stdlib.h>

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

struct Softmax* createSoftmax(int nInput, int nClass){
	struct Softmax* softmax = (struct Softmax*) malloc(sizeof(struct Softmax));
	softmax->jocobian = (struct Matrix**) malloc(sizeof(struct Matrix*) * nInput);
	for(int i = 0; i < nInput; i++){
		softmax->jocobian[i] = createMatrix(nClass, nClass);
	}
	softmax->softmaxValue = createMatrix(nInput, nClass);
	softmax->dSoftmax = createMatrix(nInput, nClass);
	softmax->nInput = nInput;
	softmax->nClass = nClass;
	
	return softmax;
}
/*
e^x1/(e^x1 + e^x2 + ex3)
e^x1(e^x1 +e^x2 + e^x3) - e^2x1 / (e^x1 + e^x2 + e^x3)^2
e^x1.e^x2 + e^x1.e^x3 / (e^x1 + e^x2 + e^x3)^2
e^x1(e^x2 + .e^x3) / (e^x1 + e^x2 + e^x3)^2
s1.(s2 + s3)
s1(1 - s1)

e^x1/(e^x1 + e^x2 + ex3)
-e^x1.e^x2/(e^x1 + e^x2 + ex3)^2
-s1/s2
*/
struct Matrix* forwardSoftmax(struct Matrix* matrix, struct Softmax* softmax){
	for(int i = 0; i < softmax->softmaxValue->rows; i++){
		normalizeInput(matrix->data[i], matrix->cols);
		double totalSoftmax = 0;
		for (int j = 0; j < matrix->cols; j++){
			totalSoftmax += exp(matrix->data[i][j]);
		}
		for (int j = 0; j < softmax->softmaxValue->cols; j++){
			softmax->softmaxValue->data[i][j] = exp(matrix->data[i][j]) / totalSoftmax;
		}
	}
	
	for(int i = 0; i < softmax->nInput; i++){
		for (int j = 0; j < softmax->nClass; j++){
			for (int l = 0; l < softmax->nClass; l++){
				if (j == l ){
					softmax->jocobian[i]->data[j][l] = softmax->softmaxValue->data[i][j]*(1 - softmax->softmaxValue->data[i][j]);
				}
				else{
					softmax->jocobian[i]->data[j][l] = -(softmax->softmaxValue->data[i][j] * softmax->softmaxValue->data[i][l]);
				}
			}
		} 
	}
	
	return softmax->softmaxValue;
} 


struct Matrix* backwardSoftmax(struct Matrix* dLoss, struct Softmax* softmax){
	for(int i = 0; i < softmax->nInput; i++){
		struct Matrix* output = dotMatrix(arrayToMatrix(dLoss->data[i], softmax->nClass), softmax->jocobian[i]);
		for (int j = 0; j < softmax->nClass; j++){
			softmax->dSoftmax->data[i][j] = output->data[0][j];
		}
	}
	
	return softmax->dSoftmax;
}
