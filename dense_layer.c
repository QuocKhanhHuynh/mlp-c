#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matrix.h"
#include "dense-layer.h"

double* createBias(int nNeuron){
	double* newBias = (double*) malloc(sizeof(double) * nNeuron);
	for(int i = 0; i < nNeuron; i++){
		newBias[i] = 0.0;
	}
	
	return newBias; 
}

void setLayerW(struct Matrix* matrix){
	for (int i = 0; i < matrix->cols; i++){
		for (int j = 0; j < matrix->rows; j++){
			matrix->data[j][i] = 0.001 * rand();
		}
	}
}

struct DenseLayer* createLayer(int nInput, int nNeuron){
	struct DenseLayer* layer = (struct DenseLayer*) malloc(sizeof(struct DenseLayer));
	layer->nInput = nInput;
	layer->nNeuron = nNeuron;
	
	layer->weight = createMatrix(nInput, nNeuron);
	setLayerW(layer->weight);
	layer->bias = createBias(nNeuron);
	
	return layer;
}

struct Matrix* layerForward(struct Matrix* batchInput, struct DenseLayer* layer){
	struct Matrix* dotResult = dotMatrix(batchInput, layer->weight);
	
	for (int i = 0; i < dotResult->rows; i++){
		for (int j = 0; j < dotResult->cols; j++){
			dotResult->data[i][j] += layer->bias[j];
		}
	}
	
	layer->input = batchInput;
	
	return dotResult;
}

struct Matrix* layerbackward(struct DenseLayer* layer,  struct Matrix* gradient){
	layer->dInput = dotMatrix(gradient, matrixT(layer->weight));
	layer->dWeight = dotMatrix(matrixT(layer->input), gradient);
	layer->dBias = meanMatrixWithDim(gradient, 1);
	
	return layer->dInput;
} 

/*int main(){
	
	struct Matrix* batchInput = createMatrix(3, 2);
	batchInput->data[0][0] = 0.1;
	batchInput->data[0][1] = 0.2;
	
	batchInput->data[1][0] = 0.3;
	batchInput->data[1][1] = 0.4;
	
	batchInput->data[2][0] = 0.5;
	batchInput->data[2][1] = 0.6;
	
	printf("input\n");
	printMatrix(batchInput);
	printf("----------------------\n");
	struct DenseLayer* layer = createLayer(2, 4);
	printf("W\n");
	printMatrix(layer->matrix);
	printf("----------------------\n");
	printf("bias\n");
	for (int i = 0; i < layer->nNeuron; i++){
		printf("%f ", layer->bias[i]);
	}
	printf("\n-----------------------\n");
	struct Matrix* resultForward = forward(batchInput, layer);
	printf("forward\n");
	printMatrix(resultForward);
		
	return 0;
}*/
