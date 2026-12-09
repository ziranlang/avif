/* Registers the AVIF decoder with the optional Linux image host. */
#include "decode.h"
#include "../../src/platform/x11/images.h"

static unsigned char *decode(const AppImage *image, int *width, int *height) {
  return avif_decode_rgba(image->bytes, image->length, width, height);
}

void x11_avif_prepare(void) {
  x11_image_decoder("image/avif", decode);
}
