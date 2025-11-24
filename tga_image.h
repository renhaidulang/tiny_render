#ifndef _TGA_IMAGE_H_
#define _TGA_IMAGE_H_

#include <stdbool.h>
#include <stdint.h>

/* This enum defines the bytes per pixel (bpp) of the TGA image. */
typedef enum TGA_format {
    TGA_FORMAT_GRAYSCALE = 1,
    TGA_FORMAT_RGB = 3,
    TGA_FORMAT_RGBA = 4
} TGA_format;

typedef struct TGA_color {
    union {
        struct {
            uint8_t blue;
            uint8_t green;
            uint8_t red;
            uint8_t alpha;
        };
        uint8_t bgra[4];
        uint32_t raw;
    };

    TGA_format format;
} TGA_color;

typedef struct TGA_image {
    uint8_t* data;
    uint32_t width;
    uint32_t height;
    TGA_format format;
} TGA_image;

bool TGA_image_create(uint32_t width, uint32_t height, TGA_format format, TGA_image *image);
void TGA_image_destroy(TGA_image *image);

bool TGA_image_write_to_file(const char *file_name, TGA_image *image);

bool TGA_image_set(TGA_image *image, uint32_t x, uint32_t y, TGA_color *color);

#endif /* _TGA_IMAGE_H_ */
