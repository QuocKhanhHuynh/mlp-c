#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matrix.h"
#include "loss.h"

struct CategoricalCrossEntropy* createCategoricalCrossEntropy(int nInput, int nSoftmax){
	struct CategoricalCrossEntropy* categoricalCrossEntropy = (struct CategoricalCrossEntropy*) malloc(sizeof(struct CategoricalCrossEntropy));
	categoricalCrossEntropy->loss = 0;
	categoricalCrossEntropy->dLoss = createMatrix(nInput, nSoftmax);
	
	return categoricalCrossEntropy;
}

void cliping(struct Matrix* features){
	for (int i = 0; i < features->rows; i++){
		for (int j = 0; j < features->cols; j++){
			if (features->data[i][j] == 0.0){
				features->data[i][j] = pow(10, -7);
			}
			else if (features->data[i][j] == 1){
				features->data[i][j] = 1 - pow(10, -7);
			}
		}
	}
}

double categoricalCrossEntropyForward(struct Matrix* features, struct Matrix* confidence, struct CategoricalCrossEntropy* createCategoricalCrossEntropy){
	cliping(features);
	for (int i = 0; i < features->rows; i++){
		double total = 0;
		for (int j = 0; j < features->cols; j++){
			total += -(confidence->data[i][j] * log(features->data[i][j]));
		}
		
		createCategoricalCrossEntropy->loss += total / features->rows;
	}
	
	return createCategoricalCrossEntropy->loss;
}

struct Matrix* categoricalCrossEntropyBackward(struct Matrix* features, struct Matrix* confidence, struct CategoricalCrossEntropy* createCategoricalCrossEntropy){
	cliping(features);
	for (int i = 0; i < features->rows; i++){
		for (int j = 0; j < features->cols; j++){
			createCategoricalCrossEntropy->dLoss->data[i][j] = -(confidence->data[i][j]) / features->data[i][j];
		}
	}
	
	return createCategoricalCrossEntropy->dLoss;
}
