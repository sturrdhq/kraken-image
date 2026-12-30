#ifndef KRAKEN_IMAGE_SHIM_H
#define KRAKEN_IMAGE_SHIM_H

#include <stddef.h>
#include <stdint.h>

/* Probe dimensions and channel count without decoding full pixel buffers. */
int kimg_info_file(const char *path, int *w, int *h, int *comp);
int kimg_info_mem(const uint8_t *data, int len, int *w, int *h, int *comp);

/* Decode PNG, JPEG, BMP, TGA, GIF, PSD, HDR, PIC, or PNM into tightly packed pixels. */
uint8_t *kimg_load_file(const char *path, int desired_channels, int *w, int *h, int *orig_comp);
uint8_t *kimg_load_mem(const uint8_t *data, int len, int desired_channels, int *w, int *h, int *orig_comp);

/* Decode all frames of an animated GIF from memory into RGBA frames + per-frame delays (ms). */
uint8_t *kimg_load_gif_mem(
    const uint8_t *data,
    int len,
    int *w,
    int *h,
    int *frames,
    int *comp,
    int **delays_out
);

void kimg_free(void *ptr);
void kimg_free_ints(int *ptr);
int kimg_get_int(const int *arr, int index);
const char *kimg_last_error(void);

/* Write encoded images directly to disk. Return non-zero on success. */
int kimg_write_png(const char *path, int w, int h, int comp, const uint8_t *data, int stride);
int kimg_write_jpg(const char *path, int w, int h, int comp, const uint8_t *data, int quality);
int kimg_write_bmp(const char *path, int w, int h, int comp, const uint8_t *data);
int kimg_write_tga(const char *path, int w, int h, int comp, const uint8_t *data);

/* Encode images into newly malloc'd memory buffers (free with kimg_free). */
uint8_t *kimg_encode_png_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len);
uint8_t *kimg_encode_jpg_mem(int w, int h, int comp, const uint8_t *data, int quality, size_t *out_len);
uint8_t *kimg_encode_bmp_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len);
uint8_t *kimg_encode_tga_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len);

/* High-quality image resampling (filter: 0=default, 1=box, 2=triangle, 3=cubic_bspline, 4=catmull_rom, 5=mitchell). */
int kimg_resize(
    const uint8_t *in_pixels,
    int in_w,
    int in_h,
    uint8_t *out_pixels,
    int out_w,
    int out_h,
    int channels,
    int filter,
    int srgb
);

#endif
