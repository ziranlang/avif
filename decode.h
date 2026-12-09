#ifndef ZIRAN_AVIF_DECODE_H
#define ZIRAN_AVIF_DECODE_H

#include <stddef.h>

/*
 * Decodes the first frame of an AVIF image to tightly packed, top-down,
 * unpremultiplied 8-bit RGBA. Returns NULL for invalid data or images larger
 * than 16384 pixels on a side or 16777216 pixels in total. The caller frees
 * the result.
 */
unsigned char *avif_decode_rgba(const unsigned char *bytes, size_t length, int *width,
                                int *height);

#endif
