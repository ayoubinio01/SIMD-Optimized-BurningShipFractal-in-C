typedef struct ColorPixel(*coloring_implementation)(unsigned int, unsigned int, float complex);

extern coloring_implementation CHOSEN_COLORING;

struct ColorPixel random_coloring(unsigned int iterations, unsigned int maxIterations, float complex c);

struct ColorPixel grayscale_coloring(unsigned int iterations, unsigned int maxIterations, float complex c);

struct ColorPixel
two_color_approximation_coloring(unsigned int iterations, unsigned int maxIterations, float complex c);
