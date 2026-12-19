#include <stdio.h>
#include "matrix.h"

int main(){
	struct Matrix* aMatrix = createMatrix(2,3);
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
	printMatrix(newMatrixT);
	return 0;
}
