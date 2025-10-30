#include <stdlib.h>
#include <complex.h>
#include <math.h>

#include "implementations.h"
#include "../coloring.h"
#include "naive.h"

/**
 * V1: Naive, unoptimierte Implementierung
 */
void burning_ship_naive(float complex start, size_t width, size_t height, float res, unsigned n, unsigned char *img) {
	struct ColorPixel *const pixels = (struct ColorPixel *) img;

	float startReal = crealf(start);
	float startImag = cimagf(start);

	for (size_t pixelY = 0; pixelY < height; pixelY++) {
		for (size_t pixelX = 0; pixelX < width; pixelX++) {
			struct ColorPixel *const pixel = &pixels[pixelX + pixelY * width];

			float complex c = (startReal + (float) pixelX * res) + ((startImag + (float) pixelY * res) * I);

			unsigned int iterations = 0;
			float complex z = 0;

			while (fabsf(crealf(z)) + fabsf(cimagf(z)) < 4 // Solange Wert klein bleibt, Bailout Value 4
				   && iterations < n) {
				z = fabsf(crealf(z)) + fabsf(cimagf(z)) * I; // Absoluter Wert |z|
				z = z * z + c; // z^2 + c

				iterations++;
			}

			*pixel = CHOSEN_COLORING(iterations, n, c);
		}
	}
}
