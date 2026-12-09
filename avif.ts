import type { Resource } from "ziran";

export interface DecodedImage {
  width: number;
  height: number;
  image: Resource;
}

/** Decode the first AVIF frame into a portable RGBA resource. */
export const decode = native("avif.decode") as (
  image: Resource
) => DecodedImage | undefined;
