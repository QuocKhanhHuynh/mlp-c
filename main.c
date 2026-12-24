#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"
#include "expand-math.h"
#include "dense-layer.h"
#include "relu.h" 
#include "softmax.h"
#include  "loss.h"

int main(){
	/*struct Matrix* aMatrix = createMatrix(2,3);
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
	printMatrix(newMatrixT);*/
	
	/*double a = randn();
	printf("%d", RAND_MAX);*/
	
	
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
	struct DenseLayer* layer = createLayer(2, 3);
	printf("W\n");
	printMatrix(layer->weight);
	printf("----------------------\n");
	printf("bias\n");
	for (int i = 0; i < layer->nNeuron; i++){
		printf("%f ", layer->bias[i]);
	}
	printf("\n-----------------------\n");
	struct Matrix* resultForward = layerForward(batchInput, layer);
	printf("forward\n");
	printMatrix(resultForward);
	printf("-----------------------\n");
	printf("relu\n");
	struct Relu* relu = createRelu(3, 3);
	reluForward(resultForward, relu);
	printMatrix(relu->activation);
	printf("-----------------------\n");
	printf("softmax\n");
	struct Softmax* softmax = createSoftmax(3, 3);
	forwardSoftmax(resultForward, softmax);
	printMatrix(softmax->softmaxValue);
	printf("-----------------------\n");
	printf("jocobian\n");
	for (int i = 0; i < softmax->nInput; i++){
		printMatrix(softmax->jocobian[i]);
		printf("\n");
	} 
	printf("-----------------------\n");
	printf("y matrix\n");
	struct Matrix* yConfidence = createMatrix(3, 3);
	yConfidence->data[0][0] = 0.1;
	yConfidence->data[0][1] = 0.2;
	yConfidence->data[0][2] = 0.7;
	
	yConfidence->data[1][0] = 0.3;
	yConfidence->data[1][1] = 0.5;
	yConfidence->data[1][2] = 0.2;
	
	yConfidence->data[2][0] = 0.6;
	yConfidence->data[2][1] = 0.1;
	yConfidence->data[2][2] = 0.3;
	
	printMatrix(yConfidence);
	
	printf("-----------------------\n");
	struct CategoricalCrossEntropy* categoricalCrossEntropy = createCategoricalCrossEntropy(3, 3);
	categoricalCrossEntropyForward(softmax->softmaxValue, yConfidence, categoricalCrossEntropy);
	printf("loss: %f\n", categoricalCrossEntropy->loss);
	printf("-----------------------\n");
	printf("dloss\n");
	categoricalCrossEntropyBackward(softmax->softmaxValue, yConfidence, categoricalCrossEntropy);
	printMatrix(categoricalCrossEntropy->dLoss);
	printf("-----------------------\n");
	printf("dSoftmax\n");
	backwardSoftmax(categoricalCrossEntropy->dLoss, softmax);
	printMatrix(softmax->dSoftmax);
	printf("-----------------------\n");
	printf("gradient\n");
	struct Matrix* gradient = createMatrix(3, 3);
	gradient->data[0][0] = 0.12;
	gradient->data[0][1] = -0.25;
	gradient->data[0][2] = 0.34;
	
	gradient->data[1][0] = -0.18;
	gradient->data[1][1] = 0.42;
	gradient->data[1][2] = 0.15;
	
	gradient->data[2][0] = 0.27;
	gradient->data[2][1] = -0.31;
	gradient->data[2][2] = 0.08;
	
	printMatrix(gradient);
	printf("-----------------------\n");
	printf("diput\n");
	layerbackward(layer, gradient);
	printMatrix(layer->dInput);
	printf("-----------------------\n");
	printf("dweight\n");
	printMatrix(layer->dWeight);
	printf("-----------------------\n");
	printf("dbias\n");
	for (int i = 0; i < layer->nNeuron; i++){
		printf("%f ", layer->dBias[i]);
	}
	printf("\n-----------------------\n");
	printf("drelu\n");
	reluBackward(gradient, relu);
	printMatrix(relu->dActivation);
	
	return 0;
}
