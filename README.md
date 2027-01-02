# image

Zero-dependency image decoding, encoding, resizing, filtering, compositing, and 2D drawing library for Kraken, powered by vendored `stb_image` and `stb_image_write`. Everything else, also the resizing, is written in Kraken.

## Add to a project

```sh
kraken add github.com/sturrdhq/kraken-image
```

No `brew install` or system packages required — the C codecs compile directly with your project.

## Quick start

```kraken
import "image"

fn main() fails str {
    // Load any PNG, JPEG, BMP, TGA, or GIF
    let photo = try image.open("photo.jpg")

    // Aspect-preserving thumbnail and save by extension
    let thumb = try photo.resize_fit(320, 320)
    try thumb.save("thumb.png")

    // Draw a badge from scratch
    let mut card = image.new(256, 256)
    image.fill_gradient_v(&mut card, image.rgb(6u8, 34u8, 43u8), image.rgb(14u8, 51u8, 62u8))
    image.fill_circle(&mut card, 128, 128, 64, image.rgb(255u8, 91u8, 58u8))
    try card.save("badge.png")
}
```

## Everyday API

- **Load and probe:** `image.open(path)`, `image.decode(bytes)`, `image.probe(path)`, `image.probe_bytes(bytes)`, `image.decode_gif(bytes)`.
- **Save and encode:** `img.save(path)` (auto by extension), `save_png`, `save_jpeg(path, quality)`, `save_bmp`, `save_tga`, plus in-memory `to_png`, `to_jpeg`, `to_bmp`, `to_tga`.
- **Resize:** `img.resize(w, h)`, `img.resize_fit(max_w, max_h)`, `img.resize_cover(w, h)`, and `img.resize_with(w, h, Filter, srgb)`. It mixes light and not the numbers in the file, so that nothing gets too dark, and colours of transparent pixels don't shine through at an edge.
- **Transforms & filters:** `image.crop`, `flip_h`, `flip_v`, `rotate_90`/`180`/`270`, `grayscale`, `invert`, `brightness`, `contrast`, `threshold`, `box_blur`, `sharpen`, `edge_detect`, `convolve3x3`.
- **Compositing & 2D drawing:** `image.blit`, `copy_rect`, `fill`, `fill_rect`, `stroke_rect`, `draw_line`, `fill_circle`, `fill_gradient_v`, `fill_gradient_h`, and `Color.hex` / `lerp` / `blend_over`.

## Images from outside

- `open`, `decode` and `decode_gif` take at most 100 million pixels, because a file of a few bytes can claim to be huge. For images that users send you, take the smallest limit that works: `image.decode_up_to(&data, 20000000)`. An image needs 4 bytes for each pixel, and up to three times as much while it is read, or five times for a PNG with 16 bits.
- PNG, JPEG, BMP, TGA, GIF and PNM can be read, and PNG, JPEG, BMP and TGA written. JPEG and TGA can't be larger than 65,535 pixels on one side.
- The C code that reads the files is [stb](https://github.com/nothings/stb), which is in the public domain.

## License

MIT, see [LICENSE](LICENSE). The files `c/stb_*.h` are in the public domain.
