#include "decode.h"

#include <avif/avif.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_EDGE 16384
#define MAX_PIXELS 16777216

unsigned char *avif_decode_rgba(const unsigned char *bytes, size_t length, int *width,
                                int *height) {
  avifDecoder *decoder = avifDecoderCreate();
  if (!decoder) {
    return NULL;
  }
  decoder->imageDimensionLimit = MAX_EDGE;
  decoder->imageSizeLimit = MAX_PIXELS;

  unsigned char *rgba = NULL;
  if (avifDecoderSetIOMemory(decoder, bytes, length) == AVIF_RESULT_OK &&
      avifDecoderParse(decoder) == AVIF_RESULT_OK &&
      avifDecoderNextImage(decoder) == AVIF_RESULT_OK) {
    const avifImage *image = decoder->image;
    uint64_t pixels = (uint64_t)image->width * image->height;
    if (image->width && image->height && image->width <= MAX_EDGE &&
        image->height <= MAX_EDGE && pixels <= MAX_PIXELS) {
      avifRGBImage output;
      avifRGBImageSetDefaults(&output, image);
      output.format = AVIF_RGB_FORMAT_RGBA;
      output.depth = 8;
      output.rowBytes = image->width * 4;
      rgba = malloc((size_t)output.rowBytes * image->height);
      output.pixels = rgba;
      if (rgba && avifImageYUVToRGB(image, &output) == AVIF_RESULT_OK) {
        *width = (int)image->width;
        *height = (int)image->height;
      } else {
        free(rgba);
        rgba = NULL;
      }
    }
  }
  avifDecoderDestroy(decoder);
  return rgba;
}
