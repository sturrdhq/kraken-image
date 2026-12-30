#include "image_shim.h"

#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize.h"

int kimg_info_file(const char *path, int *w, int *h, int *comp) {
    return stbi_info(path, w, h, comp);
}

int kimg_info_mem(const uint8_t *data, int len, int *w, int *h, int *comp) {
    return stbi_info_from_memory(data, len, w, h, comp);
}

uint8_t *kimg_load_file(const char *path, int desired_channels, int *w, int *h, int *orig_comp) {
    return stbi_load(path, w, h, orig_comp, desired_channels);
}

uint8_t *kimg_load_mem(const uint8_t *data, int len, int desired_channels, int *w, int *h, int *orig_comp) {
    return stbi_load_from_memory(data, len, w, h, orig_comp, desired_channels);
}

uint8_t *kimg_load_gif_mem(
    const uint8_t *data,
    int len,
    int *w,
    int *h,
    int *frames,
    int *comp,
    int **delays_out
) {
    return stbi_load_gif_from_memory(data, len, delays_out, w, h, frames, comp, 4);
}

void kimg_free(void *ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

void kimg_free_ints(int *ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

int kimg_get_int(const int *arr, int index) {
    if (arr == NULL || index < 0) {
        return 0;
    }
    return arr[index];
}

const char *kimg_last_error(void) {
    const char *msg = stbi_failure_reason();
    return msg != NULL ? msg : "unknown image error";
}

int kimg_write_png(const char *path, int w, int h, int comp, const uint8_t *data, int stride) {
    return stbi_write_png(path, w, h, comp, data, stride);
}

int kimg_write_jpg(const char *path, int w, int h, int comp, const uint8_t *data, int quality) {
    return stbi_write_jpg(path, w, h, comp, data, quality);
}

int kimg_write_bmp(const char *path, int w, int h, int comp, const uint8_t *data) {
    return stbi_write_bmp(path, w, h, comp, data);
}

int kimg_write_tga(const char *path, int w, int h, int comp, const uint8_t *data) {
    return stbi_write_tga(path, w, h, comp, data);
}

typedef struct {
    uint8_t *data;
    size_t len;
    size_t cap;
    int oom;
} kimg_buf;

static void kimg_write_cb(void *ctx, void *chunk, int size) {
    kimg_buf *b = (kimg_buf *)ctx;
    if (b->oom || size <= 0) {
        return;
    }
    size_t need = b->len + (size_t)size;
    if (need > b->cap) {
        size_t next = b->cap == 0 ? 4096 : b->cap * 2;
        while (next < need) {
            next *= 2;
        }
        uint8_t *grown = (uint8_t *)realloc(b->data, next);
        if (grown == NULL) {
            b->oom = 1;
            return;
        }
        b->data = grown;
        b->cap = next;
    }
    memcpy(b->data + b->len, chunk, (size_t)size);
    b->len += (size_t)size;
}

static uint8_t *kimg_finish_buf(kimg_buf *b, int ok, size_t *out_len) {
    if (!ok || b->oom || b->data == NULL) {
        free(b->data);
        *out_len = 0;
        return NULL;
    }
    *out_len = b->len;
    return b->data;
}

uint8_t *kimg_encode_png_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len) {
    kimg_buf b = {0};
    int ok = stbi_write_png_to_func(kimg_write_cb, &b, w, h, comp, data, w * comp);
    return kimg_finish_buf(&b, ok, out_len);
}

uint8_t *kimg_encode_jpg_mem(int w, int h, int comp, const uint8_t *data, int quality, size_t *out_len) {
    kimg_buf b = {0};
    int ok = stbi_write_jpg_to_func(kimg_write_cb, &b, w, h, comp, data, quality);
    return kimg_finish_buf(&b, ok, out_len);
}

uint8_t *kimg_encode_bmp_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len) {
    kimg_buf b = {0};
    int ok = stbi_write_bmp_to_func(kimg_write_cb, &b, w, h, comp, data);
    return kimg_finish_buf(&b, ok, out_len);
}

uint8_t *kimg_encode_tga_mem(int w, int h, int comp, const uint8_t *data, size_t *out_len) {
    kimg_buf b = {0};
    int ok = stbi_write_tga_to_func(kimg_write_cb, &b, w, h, comp, data);
    return kimg_finish_buf(&b, ok, out_len);
}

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
) {
    stbir_filter f = STBIR_FILTER_DEFAULT;
    switch (filter) {
        case 1: f = STBIR_FILTER_BOX; break;
        case 2: f = STBIR_FILTER_TRIANGLE; break;
        case 3: f = STBIR_FILTER_CUBICBSPLINE; break;
        case 4: f = STBIR_FILTER_CATMULLROM; break;
        case 5: f = STBIR_FILTER_MITCHELL; break;
        default: f = STBIR_FILTER_DEFAULT; break;
    }
    stbir_colorspace cs = srgb ? STBIR_COLORSPACE_SRGB : STBIR_COLORSPACE_LINEAR;
    int alpha_ch = channels == 4 ? 3 : STBIR_ALPHA_CHANNEL_NONE;
    return stbir_resize_uint8_generic(
        in_pixels, in_w, in_h, in_w * channels,
        out_pixels, out_w, out_h, out_w * channels,
        channels, alpha_ch, 0,
        STBIR_EDGE_CLAMP, f, cs, NULL
    );
}
