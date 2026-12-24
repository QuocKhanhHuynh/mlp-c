#ifndef SOFTMAX_H 
#define SOFTMAX_H
#include "matrix.h"

struct Softmax{
	int nInput;
	int nClass;
	struct Matrix* softmaxValue;
	struct Matrix** jocobian; 
	struct Matrix* dSoftmax;
};

struct Softmax* createSoftmax(int nInput, int nClass);
struct Matrix* forwardSoftmax(struct Matrix* matrix, struct Softmax* softmax);
struct Matrix* backwardSoftmax(struct Matrix* dLoss, struct Softmax* softmax);

#endif
