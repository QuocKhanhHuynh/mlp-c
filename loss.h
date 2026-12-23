#ifndef LOSS_H 
#define LOSS_H
#include "matrix.h"

struct CategoricalCrossEntropy{
	double loss;
	struct Matrix* dLoss;
};

struct CategoricalCrossEntropy* createCategoricalCrossEntropy(int nInput, int nSoftmax);
double categoricalCrossEntropyForward(struct Matrix* features, struct Matrix* confidence, struct CategoricalCrossEntropy* createCategoricalCrossEntropy);
struct Matrix* categoricalCrossEntropyBackward(struct Matrix* features, struct Matrix* confidence, struct CategoricalCrossEntropy* createCategoricalCrossEntropy);

#endif
