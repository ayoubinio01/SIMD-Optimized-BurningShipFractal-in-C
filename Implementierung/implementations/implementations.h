typedef void(*burning_ship_implementation)(float complex, size_t, size_t, float, unsigned, unsigned char *);

#pragma pack(push, implementations, 1) // Padding verhindern

struct ColorPixel {
	unsigned char b, g, r;
} ColorPixel;

#pragma pack(pop, implementations)
