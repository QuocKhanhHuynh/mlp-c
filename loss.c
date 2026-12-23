#include <stdio.h>
#include <math.h>
#include "matrix.h"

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

double categoricalCrossEntropy(struct Matrix* features, struct Matrix* confidence){
	cliping(features);
	double loss = 0;
	for (int i = 0; i < features->rows; i++){
		double total = 0;
		for (int j = 0; j < features->cols; j++){
			total += -(confidence->data[i][j] * log(features->data[i][j]));
		}
		
		loss += total / features->rows;
	}
	
	return loss;
}
