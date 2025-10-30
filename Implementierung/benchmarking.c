// Ermöglicht timespec, etc.:
#define _POSIX_C_SOURCE 199309L

#include <stdlib.h>
#include <stdio.h>
#include <complex.h>
#include <time.h>
#include <unistd.h>

#include "implementations/implementations.h"

#include "benchmarking.h"

double milliseconds_from_timespec(struct timespec ts) {
	time_t seconds = ts.tv_sec;
	double milliSeconds = (double) ts.tv_nsec / 1000000.0;

	return (double) seconds * 1000.0 + milliSeconds;
}

#define MEASURE_TIME(varName) struct timespec varName; clock_gettime(CLOCK_MONOTONIC, &(varName));

void benchmark(burning_ship_implementation implementation, int benchmarkIterations,
			   float complex start, size_t width, size_t height, float res, unsigned n, unsigned char *img) {
	printf("Im Benchmark-Modus mit %d Iterationen gestartet!\n\n", benchmarkIterations);

	MEASURE_TIME(totalBegin);

	static const int PASSES = 3;
	double passSum = 0.0;

	for (int x = 0; x < PASSES; x++) {
		printf("Starte Durchlauf %d\n", x + 1);
		MEASURE_TIME(passBegin);

		for (int i = 0; i < benchmarkIterations; ++i) {
			implementation(start, width, height, res, n, img);
		}

		MEASURE_TIME(passEnd);
		double pass = milliseconds_from_timespec(passEnd) - milliseconds_from_timespec(passBegin);
		passSum += pass;

		printf("\tDurchgelaufen in %.5f ms\n", pass);
		printf("\tDurchschnittliche Iteration: %.5f ms\n\n", pass / benchmarkIterations);

		sleep(1);
	}

	MEASURE_TIME(totalEnd);
	double total = milliseconds_from_timespec(totalEnd) - milliseconds_from_timespec(totalBegin);

	printf("\n================\nGesamte Zeit (inkl. Sleeps): %.5f ms\nDurchschnittlicher Durchlauf: %.5f ms\nDurchschnittliche Iteration: %.5f ms\n",
		   total, passSum / PASSES, passSum / (PASSES * benchmarkIterations));
}
