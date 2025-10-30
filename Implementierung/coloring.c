#include <stdlib.h>
#include <complex.h>
#include <stdbool.h>

#include "implementations/implementations.h"
#include "coloring.h"

static const struct ColorPixel BLACK = {
		.r = 0,
		.b = 0,
		.g = 0
};

static struct ColorPixel RANDOM_COLORS[4096];
static bool SET_RANDOM_COLORS = false;

struct ColorPixel random_coloring(unsigned int iterations, unsigned int maxIterations, float complex c) {
	if (!SET_RANDOM_COLORS) { // Einmalig ausführen
		SET_RANDOM_COLORS = true;
		srand(0);

		for (int i = 0; i < 4096; ++i) {
			RANDOM_COLORS[i].r = rand() % 256;
			RANDOM_COLORS[i].g = rand() % 256;
			RANDOM_COLORS[i].b = rand() % 256;
		}
	}

	if (iterations == maxIterations) {
		return BLACK;
	}

	return RANDOM_COLORS[iterations % 4096];
}

struct ColorPixel grayscale_coloring(unsigned int iterations, unsigned int maxIterations, float complex c) {
	if (iterations == maxIterations) {
		return BLACK;
	}

	float t = (float) iterations / (float) maxIterations;

	struct ColorPixel color = {
			.r = (t * 255.F),
			.g = (t * 255.F),
			.b = (t * 255.F)
	};
	return color;
}

struct ColorPixel
two_color_approximation_coloring(unsigned int iterations, unsigned int maxIterations, float complex c) {
	if (iterations == maxIterations) {
		return BLACK;
	}

	float colorIteration = ((float) iterations * 255.F) / (float) maxIterations;
	struct ColorPixel color;

	if (iterations >= maxIterations / 2) { // An der Nähe vom Schiff blau färben
		color.r = 255;
		color.g = 255.F - colorIteration;
		color.b = 255.F - colorIteration;
	} else { // Sonst dunkles, abwechselndes Blau
		color.r = 0.5F * colorIteration;
		color.g = 0.5F * (128.F - colorIteration);
		color.b = 0.5F * (128.F - colorIteration);

		if (iterations % 2 == 0) {
			color.r = (color.r * 2) % 256;
			color.g = (color.g * 2) % 256;
			color.b = (color.b * 2) % 256;
		}
	}

	return color;
}

coloring_implementation CHOSEN_COLORING = two_color_approximation_coloring; // Muss Global sein, um Funktionssignatur nicht zu ändern
