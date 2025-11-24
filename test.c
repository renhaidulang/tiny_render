#include "tga_image.h"

#include <stdlib.h>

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

    int y = ay;
    int error = 0;
    for (int x = ax; x <= bx; x++) {
        if (is_steep)
            TGA_image_set(image, y, x, color);
        else
            TGA_image_set(image, x, y, color);

        error += 2 * (by - ay);
        if (error > bx - ax) {
            y += by > ay ? 1 : -1;
            error -= 2 * (bx - ax);
        }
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

    for (int i = 0; i < 1 << 24; i++) {
        int ax = rand() % width;
        int ay = rand() % height;
        int bx = rand() % width;
        int by = rand() % height;

        TGA_color color;
        color.blue  = rand() % 255;
        color.green = rand() % 255;
        color.red   = rand() % 255;
        color.alpha = rand() % 255;
        line(ax, ay, bx, by, &frame_buffer, &color);
    }

    TGA_image_write_to_file("framebuffer.tga", &frame_buffer);

    TGA_image_destroy(&frame_buffer);

    return 0;
}
