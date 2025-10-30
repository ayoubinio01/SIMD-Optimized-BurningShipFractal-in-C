#include <string.h>

#include "bitmapfile.h"

// Hilfsfunktionen, um die BMP-Datei zu schreiben
// Structs eigenständig abgeleitet von https://de.wikipedia.org/wiki/Windows_Bitmap

#pragma pack(push, bitmaps, 1) // Padding verhindern, damit man eine gescheite BMP rauskriegt

struct BitmapHeaderHead {
	char magic[2];
	int fileSize;
	int reserved;
	int imageDataOffset;
} BitmapHeaderHead;

struct BitmapHeaderInfo {
	int infoHeaderSize;
	int width;
	int height;

	short planes;
	short bitCount;
	int compression;
	int imageDataSize;

	int xPerMeter;
	int yPerMeter;

	int clrUsed;
	int clrImportant;
} BitmapHeaderInfo;

#pragma pack(pop, bitmaps)

size_t bitmap_header_size() {
	return sizeof(BitmapHeaderHead) + sizeof(BitmapHeaderInfo);
}

void write_bitmap_header(unsigned char *buffer, int fileSize, int imageSize, int width, int height) {
	const int headerSize = (int) bitmap_header_size();

	struct BitmapHeaderHead head = {
			.fileSize = fileSize,
			.imageDataOffset = headerSize,
			.reserved = 0,
			.magic = {'B', 'M'}
	};

	struct BitmapHeaderInfo info = {
			.infoHeaderSize = sizeof(BitmapHeaderInfo),
			.width = width,
			.height = -height, // Minus, sonst ist es verkehrt herum
			.planes = 1,
			.bitCount = 24, // RGB, kein Alpha
			.compression = 0,
			.imageDataSize = imageSize,
			.xPerMeter = 0,
			.yPerMeter = 0,
			.clrUsed = 0,
			.clrImportant = 0
	};

	memcpy(buffer, &head, sizeof(head));
	memcpy(buffer + sizeof(head), &info, sizeof(info));
}