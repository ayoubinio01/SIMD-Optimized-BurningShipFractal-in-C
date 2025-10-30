#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <complex.h>
#include <string.h>
#include <stdbool.h>

#include "implementations/implementations.h"
#include "implementations/mainimpl.h"
#include "implementations/naive.h"

#include "bitmapfile.h"
#include "benchmarking.h"
#include "coloring.h"


const char *const HELP_SYNTAX = "Syntax: %s [Optionen]\n"
								"-V <int> - Wähle eine Implementierung (Standard: 0)\n"
								"-B <int> - Benchmark-Modus mit der angegebenen Anzahl an Iterationen (Standard: 0/Aus)\n"
								"-s <float>,<float> - Startpunkt der Berechnung im Format Realteil,Imaginärteil (Standard: -2.1,-1.5)\n"
								"-d <int>,<int> - Breite und Höhe des Bilds (Standard: 1000,1000)\n"
								"-n <int> - Maximale Anzahl Iterationen pro Pixel (Standard: 100)\n"
								"-r <float> - Schrittweite pro Pixel / Auflösung (Standard: 0.003)\n"
								"-o <string> - Dateipfad für die Bildausgabe (Standard: output.bmp)\n"
								"-C <int> - Wähle eine Färbungsstrategie (Standard: 0, nicht für alle Implementierungen verfügbar)\n"
								"-h/--help - Hilfe\n";

const burning_ship_implementation IMPLEMENTATIONS[] = {
		burning_ship, // Optimierteste Hauptimplementierung
		burning_ship_naive // Restliche Ansätze
};

/**
 * Färbungsstrategien (nur für manche Implementierungen verfügbar)
 */
const coloring_implementation COLORINGS[] = {
		two_color_approximation_coloring, // Standard
		random_coloring,
		grayscale_coloring
};

int write_to_file(unsigned char *buffer, size_t length, const char *filePath) {
	FILE *outFile = fopen(filePath, "w");
	if (outFile == NULL) {
		fprintf(stderr, "Ausgabedatei kann nicht geöffnet werden.\n");
		return EXIT_FAILURE;
	}

	size_t written = fwrite(buffer, 1, length, outFile);
	if (written != length) {
		fprintf(stderr, "Ausgabedatei konnte nicht geschrieben werden.\n");
		fclose(outFile);
		return EXIT_FAILURE;
	}

	fclose(outFile);
	return EXIT_SUCCESS;
}

/**
 * Entrypoint, welcher nur die Argumente parsed und dann die passende Implementierung aufruft
 * und das Bild schreibt
 */
int main(int argc, char **argv) {
	const char *executableName = argv[0];

#pragma region Parameter

	unsigned int implementation = 0;
	unsigned int coloringStrategy = 0;
	int benchmarkIterations = 0;

	bool validStartPoint = true;
	float startPointReal = -2.1F;
	float startPointIma = -1.5F;
	int maxIterations = 100;
	float stepSize = 0.003F;

	int width = 1000;
	int height = 1000;
	char *outPath = "output.bmp";

#pragma endregion

#pragma region Parameter parsen

	static const struct option longOptions[] = {
			{"help", 0, NULL, 'h'}, // Für --help
			{NULL,   0, NULL, 0}
	};
	int option;
	while ((option = getopt_long(argc, argv, "V:B:s:d:n:r:o:C:h", longOptions, NULL)) != -1) {
		switch (option) {
			case 'V':
				implementation = strtoul(optarg, NULL, 10);
				break;
			case 'B':
				benchmarkIterations = (int) strtol(optarg, NULL, 10);
				break;

			case 's': {
				char *comma;
				startPointReal = strtof(optarg, &comma);
				if (comma[0] != ',') { // Es muss ein Komma folgen
					validStartPoint = false;
				} else {
					startPointIma = strtof(comma + 1, NULL);
				}
				break;
			}
			case 'n':
				maxIterations = (int) strtol(optarg, NULL, 10);
				break;
			case 'r':
				stepSize = strtof(optarg, NULL);
				break;

			case 'd': {
				char *comma;
				width = (int) strtol(optarg, &comma, 10);
				if (comma[0] != ',') { // Es muss ein Komma folgen
					height = -1;
				} else {
					height = (int) strtol(comma + 1, NULL, 10);
				}
				break;
			}
			case 'o':
				outPath = optarg;
				break;

			case 'C':
				coloringStrategy = strtoul(optarg, NULL, 10);
				break;

			case 'h':
				printf(HELP_SYNTAX, executableName);
				return EXIT_SUCCESS;
			case ':':
				fprintf(stderr, "Ein Parameter fehlt für ein angegebenes Argument.\n");
				return EXIT_FAILURE;
			default:
				fprintf(stderr, "Ungültiger Syntax! Benutze %s --help für Hilfe.\n", executableName);
				return EXIT_FAILURE;
		}
	}

#pragma endregion

#pragma region Argumente auf Richtigkeit prüfen

	unsigned int implementationCount = sizeof(IMPLEMENTATIONS) / sizeof(burning_ship_implementation);
	if (implementation >= implementationCount) {
		fprintf(stderr, "Diese Implementierung existiert nicht.\n");
		return EXIT_FAILURE;
	}
	unsigned int coloringsCount = sizeof(COLORINGS) / sizeof(coloring_implementation);
	if (coloringStrategy >= coloringsCount) {
		fprintf(stderr, "Diese Färbungsstrategie existiert nicht.\n");
		return EXIT_FAILURE;
	}

	if (benchmarkIterations < 0) {
		fprintf(stderr, "Der Benchmark-Parameter ist ungültig.\n");
		return EXIT_FAILURE;
	}
	if (maxIterations <= 0) {
		fprintf(stderr, "Die maximalen Iterationen müssen mindestens 1 sein.\n");
		return EXIT_FAILURE;
	}
	if (stepSize <= 0.F) {
		fprintf(stderr, "Die Schrittgröße ist ungültig.\n");
		return EXIT_FAILURE;
	}
	if (width <= 0) {
		fprintf(stderr, "Die Bildbreite ist ungültig.\n");
		return EXIT_FAILURE;
	}
	if (height <= 0) {
		fprintf(stderr, "Die Bildhöhe ist ungültig.\n");
		return EXIT_FAILURE;
	}

	if (!validStartPoint) {
		fprintf(stderr, "Der Startpunkt wurde nicht richtig angegeben.\n");
		return EXIT_FAILURE;
	}

#pragma endregion


	size_t imageBufferSize = width * height * sizeof(ColorPixel);
	size_t bmpHeaderSize = bitmap_header_size();
	size_t bmpSize = imageBufferSize + bmpHeaderSize;
	unsigned char *bmpBuffer = malloc(bmpSize);
	if (bmpBuffer == NULL) {
		fprintf(stderr, "Speicherallokation von %.1f MB fehlgeschlagen. Ist das Bild zu groß?\n",
				(double) bmpSize / 1.0e6);
		return EXIT_FAILURE;
	}

	burning_ship_implementation implementationFunction = IMPLEMENTATIONS[implementation];
	float complex startPoint = startPointReal + startPointIma * I;
	unsigned char *imageDataBuffer = bmpBuffer + bmpHeaderSize;

	CHOSEN_COLORING = COLORINGS[coloringStrategy];

	if (benchmarkIterations > 0) { // Falls gebenchmarkt werden soll
		benchmark(implementationFunction, benchmarkIterations, startPoint, width, height, stepSize, maxIterations,
				  imageDataBuffer);

		free(bmpBuffer);
		return EXIT_SUCCESS;
	} else {
		implementationFunction(startPoint, width, height, stepSize, maxIterations, imageDataBuffer);
	}

	write_bitmap_header(bmpBuffer, (int) bmpSize, (int) imageBufferSize, width, height);
	int status = write_to_file(bmpBuffer, bmpSize, outPath);

	free(bmpBuffer);
	return status;
}