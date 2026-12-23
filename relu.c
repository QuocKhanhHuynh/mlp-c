#include <stdio.h>
#include "matrix.h"
#include <stdlib.h>
#include "relu.h" 

struct Relu* createRelu(int nSample, int nInput){
	struct Relu* relu = (struct Relu*) malloc(sizeof(struct Relu));
	relu->activation = createMatrix(nSample, nInput);
	relu->dActivation = createMatrix(nSample, nInput);
	
	return relu;
}

struct Matrix* reluForward(struct Matrix* matrix, struct Relu* relu){
	for (int i = 0; i < matrix->rows; i++){
		for (int j = 0; j < matrix->cols; j++){
			if (matrix->data[i][j] < 0){
				relu->activation->data[i][j] = 0;
			}
			else{
				relu->activation->data[i][j] = matrix->data[i][j];
			}
		}
	}
	
	return relu->activation;
} 

struct Matrix* reluBackward(struct Matrix* gradient, struct Relu* relu){
	for (int i = 0; i < relu->activation->rows; i++){
		for (int j = 0; j < relu->activation->cols; j++){
			if (relu->activation->data[i][j] == 0){
				relu->dActivation->data[i][j] = 0;
			}
			else{
				relu->dActivation->data[i][j] = gradient->data[i][j];
			}
		}
	}
	
	return relu->dActivation;
} 
