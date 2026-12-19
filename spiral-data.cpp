
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    int label;
} Point;

Point* SpiralDataset(int num_classes, int num_samples) {
    Point *data = (Point*)malloc(
	    num_classes * num_samples * sizeof(Point)
	);

    if (data == NULL) return NULL;

    for (int c = 0; c < num_classes; c++) {
        for (int i = 0; i < num_samples; i++) {

            int index = c * num_samples + i;

            double r = (double)i / num_samples;
            double theta = 4.0 * 3.141592653589793
                         * r + 2.0 * 3.141592653589793
                         * c / num_classes;

            double noise =
                ((double)rand() / RAND_MAX - 0.5) * 0.1;

            data[index].x = r * cos(theta) + noise;
            data[index].y = r * sin(theta) + noise;
            data[index].label = c;
        }
    }

    return data;
}

int main() {
    srand(42);

    int num_classes = 3;
    int num_samples = 100;

    Point *data = SpiralDataset(num_classes, num_samples);

    if (data == NULL) return 1;

    for (int i = 0; i < num_classes * num_samples; i++) {
        printf("%.3f %.3f %d\n",
               data[i].x,
               data[i].y,
               data[i].label);
    }

    free(data);
    return 0;
}

