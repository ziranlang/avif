# AVIF

AVIF image decoding for Tao applications. Import an `.avif` file like a PNG or
WebP image and use it in `<img>` or as a 3D texture:

```tsx
import lagoon from "./lagoon.avif";

<img src={lagoon} />;
```

The Tao compiler stores the file as an `image/avif` ZX resource. On Linux,
this module decodes it: `decode.c` turns the first frame into 8-bit RGBA with
libavif, and `x11.c` registers that decoder with the image host. Native
programs and the UI runner link the module and libavif only when the program
contains AVIF resources. Images are limited to 16384 pixels on a side and
16777216 pixels in total.

Browsers decode AVIF natively. Android uses the platform decoder, which reads
AVIF from Android 12.

Build requirement on Linux: the libavif development files (`libavif-dev` on
Debian).

The previous Ziran package that lived in this repository (a `.zi` decoder API
and CLI over a pinned libavif bridge) remains in the history before the Tao
module.
