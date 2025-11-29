#include "tga_image.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TGA_MAX_CHUNK_LEN 128

#pragma pack(push, 1)
typedef struct TGA_header {
    // ID 区域
    uint8_t id_length;    // 图像ID字段长度
    uint8_t color_map_type;
    uint8_t image_type;

    // 颜色表规范
    uint16_t color_map_start;
    uint16_t color_map_length;
    uint8_t color_map_depth;    // 颜色表每项位数(15, 16, 24, 32)

    // 图像规范
    uint16_t x_origin;
    uint16_t y_origin;
    uint16_t width;
    uint16_t height;
    uint8_t  bits_per_pixel;    // (8, 16, 24, 32)
    uint8_t  image_descriptor;
} TGA_header;
#pragma pack(pop)

bool
TGA_image_create(uint32_t width, uint32_t height, TGA_format format, TGA_image *image)
{
    if (image == NULL)
        return false;

    uint8_t* data = calloc(width * height, format);
    if (data == NULL)
        return false;

    image->data = data;
    image->width = width;
    image->height = height;
    image->format = format;

    return true;
}

void
TGA_image_destroy(TGA_image *image)
{
    if (image != NULL) {
        free(image->data);
        memset(image, 0, sizeof(TGA_image));
    }
}

static bool
unload_rle_data(FILE *fp, TGA_image *image)
{
    uint8_t bpp = image->format;

    size_t num_pixels = image->width * image->height;
    size_t current_pixel = 0;
    while (current_pixel < num_pixels) {
        size_t chunk_start = current_pixel * bpp;
        size_t current_byte = current_pixel * bpp;

        bool raw = true;
        uint8_t run_length = 1;
        for (;
                run_length < TGA_MAX_CHUNK_LEN && current_pixel + run_length < num_pixels;
                run_length++) {
            bool succ_eq = true;
            for (int i = 0; succ_eq && i < bpp; i++)
                succ_eq = (image->data[current_byte + i] == image->data[current_byte + i + bpp]);

            current_byte += bpp;

            if (1 == run_length)
                raw = !succ_eq;

            if (raw && succ_eq) {
                run_length--;
                break;
            }

            if (!raw && !succ_eq)
                break;
        }

        current_pixel += run_length;
        int ret = putc(raw ? run_length - 1 : run_length + 127, fp);
        if (ret == EOF)
            return false;

        ret = fwrite(image->data + chunk_start, (raw ? run_length * bpp : bpp), 1, fp);
        if (ret == 0)
            return false;
    }

    return true;
}

bool
TGA_image_write_to_file(const char *file_name, TGA_image *image)
{
    if (file_name == NULL || image == NULL)
        return false;

    FILE *fp = fopen(file_name, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Can't open file %s\n", file_name);
        return false;
    }

    TGA_header header = {0};
    header.image_type = (image->format == TGA_FORMAT_GRAYSCALE ? 11 : 10);
    header.width  = image->width;
    header.height = image->height;
    header.bits_per_pixel = image->format << 3;

    int ret = fwrite(&header, sizeof(header), 1, fp);
    if (ret == 0)
        goto tga_write_error;

    if (!unload_rle_data(fp, image))
        goto tga_write_error;

    fclose(fp);
    return true;

tga_write_error:
    fprintf(stderr, "Can't dump the tga file %s\n", file_name);
    fclose(fp);
    return false;
}

bool
TGA_image_set(TGA_image *image, uint32_t x, uint32_t y, TGA_color *color)
{
    if (image == NULL || color == NULL)
        return false;

    if (image->data == NULL || x >= image->width || y >= image->height)
        return false;

    memcpy(image->data + (x + y * image->width) * image->format, color->bgra, image->format);
    return true;
}
