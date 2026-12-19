#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matrix.h"

struct DenseLayer{
	struct Matrix* matrix;
	double* bias;
	int nInput;
	int nNeuron;
};

double* createBias(int nNeuron){
	double* newBias = (double*) malloc(sizeof(double) * nNeuron);
	for(int i = 0; i < nNeuron; i++){
		newBias[i] = 1.0;
	}
	
	return newBias; 
}

struct DenseLayer* createLayer(int nInput, int nNeuron){
	struct DenseLayer* layer = (struct DenseLayer*) malloc(sizeof(struct DenseLayer));
	layer->nInput = nInput;
	layer->nNeuron = nNeuron;
	
	layer->matrix = createMatrix(nInput, nNeuron);
	layer->bias = createBias(nNeuron);
	
	return layer;
}

struct Matrix* forward(struct Matrix* batchInput, struct DenseLayer* layer){
	struct Matrix* dotResult = dotMatrix(batchInput, layer->matrix);
	
	for (int i = 0; i < dotResult->rows; i++){
		for (int j = 0; j < dotResult->cols; j++){
			dotResult->data[i][j] += layer->bias[j];
		}
	}
	
	return dotResult;
}

int main(){
	
	
	
	return 0;
}
