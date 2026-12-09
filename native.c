#include "decode.h"
#include "zx/runtime.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static ZxValue decode_image(ZxRuntime *runtime, ZxValue self, const ZxValue *args,
                            size_t count) {
  (void)self;
  if (count != 1 || args[0].type != ZX_OBJECT) {
    zx_error("avif.decode requires a resource");
  }
  ZxValue index = zx_get(runtime, args[0], zx_utf8(runtime, "__ziranResource"));
  if (index.type != ZX_NUMBER || !isfinite(index.number) || index.number < 0 ||
      index.number >= runtime->program.resource_count ||
      floor(index.number) != index.number) {
    zx_error("avif.decode requires a valid resource");
  }
  ZxResource *resource = &runtime->program.resources[(uint32_t)index.number];
  int width = 0, height = 0;
  unsigned char *rgba =
      avif_decode_rgba(resource->bytes, resource->length, &width, &height);
  if (!rgba) {
    return zx_void();
  }
  size_t size = (size_t)width * (size_t)height * 4;
  unsigned char *encoded = malloc(size + 8);
  if (!encoded) {
    free(rgba);
    zx_error("out of memory");
  }
  for (unsigned i = 0; i < 4; i++) {
    encoded[i] = (unsigned char)((unsigned)width >> (8 * i));
    encoded[i + 4] = (unsigned char)((unsigned)height >> (8 * i));
  }
  memcpy(encoded + 8, rgba, size);
  free(rgba);
  uint32_t image = zx_resource_append(runtime, "image/x-ziran-rgba", encoded, size + 8);
  ZxValue keys[] = {zx_utf8(runtime, "width"), zx_utf8(runtime, "height"),
                    zx_utf8(runtime, "image")};
  ZxValue values[] = {zx_number(width), zx_number(height), zx_resource(runtime, image)};
  return zx_object(runtime, keys, values, 3);
}

void zx_avif_register(ZxRuntime *runtime, void *host) {
  (void)host;
  zx_register_native(runtime, "avif.decode", decode_image);
}
