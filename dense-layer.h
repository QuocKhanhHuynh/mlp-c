#ifndef DENSE_LAYER_H
#define DENSE_LAYER_H

#include "matrix.h"

struct DenseLayer{
	int nInput;
	int nNeuron;
	
	struct Matrix* input;	
	struct Matrix* weight;
	double* bias;
	struct Matrix* dWeight;
	struct Matrix* dInput;
	matrix_type* dBias; 
};

struct DenseLayer* createLayer(int nInput, int nNeuron);
struct Matrix* layerForward(struct Matrix* batchInput, struct DenseLayer* layer);
struct Matrix* layerbackward(struct DenseLayer* layer,  struct Matrix* gradient);

#endif
