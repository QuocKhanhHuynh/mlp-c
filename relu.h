#ifndef RELU_H 
#define RELU_H

struct Relu{
	struct Matrix* activation;
	struct Matrix* dActivation;
};  

struct Relu* createRelu();
struct Matrix* reluForward(struct Matrix* matrix, struct Relu* relu);
struct Matrix* reluBackward(struct Matrix* gradient, struct Relu* relu);

#endif
