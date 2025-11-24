#include "tga_image.h"

#include <stdlib.h>

TGA_color white  = {.bgra = {255, 255, 255, 255}, TGA_FORMAT_RGB};
TGA_color green  = {.bgra = {0, 255, 0, 255}, TGA_FORMAT_RGB};
TGA_color red    = {.bgra = {0, 0, 255, 255}, TGA_FORMAT_RGB};
TGA_color blue   = {.bgra = {255, 128, 64, 255}, TGA_FORMAT_RGB};
TGA_color yellow = {.bgra = {0, 200, 255, 255}, TGA_FORMAT_RGB};

static void
swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void
line (int ax, int ay, int bx, int by, TGA_image *image, TGA_color *color)
{
    bool is_steep = abs(ax - bx) < abs(ay - by);
    if (is_steep) {
        swap(&ax, &ay);
        swap(&bx, &by);
    }

    if (ax > bx) {
        swap(&ax, &bx);
        swap(&ay, &by);
    }

    for (int x = ax; x <= bx; x++) {
        float t = (float)(x - ax) / (float)(bx - ax);
        int y = ay + (by - ay) * t;
        if (is_steep)
            TGA_image_set(image, y, x, color);
        else
            TGA_image_set(image, x, y, color);
    }
}

int
main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    uint32_t width  = 64;
    uint32_t height = 64;
    TGA_image frame_buffer;
    if (!TGA_image_create(width, height, TGA_FORMAT_RGB, &frame_buffer))
        return 1;

    uint32_t ax = 7;
    uint32_t ay = 3;
    uint32_t bx = 12;
    uint32_t by = 37;
    uint32_t cx = 62;
    uint32_t cy = 53;

    line(ax, ay, bx, by, &frame_buffer, &blue);
    line(cx, cy, bx, by, &frame_buffer, &green);
    line(cx, cy, ax, ay, &frame_buffer, &yellow);
    line(ax, ay, cx, cy, &frame_buffer, &red);

    TGA_image_set(&frame_buffer, ax, ay, &white);
    TGA_image_set(&frame_buffer, bx, by, &white);
    TGA_image_set(&frame_buffer, cx, cy, &white);

    TGA_image_write_to_file("framebuffer.tga", &frame_buffer);

    TGA_image_destroy(&frame_buffer);

    return 0;
}
