#include "tga_image.h"

TGA_color white  = {.bgra = {255, 255, 255, 255}, TGA_FORMAT_RGB};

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
    TGA_image_set(&frame_buffer, ax, ay, &white);
    TGA_image_set(&frame_buffer, bx, by, &white);
    TGA_image_set(&frame_buffer, cx, cy, &white);

    TGA_image_write_to_file("framebuffer.tga", &frame_buffer);

    TGA_image_destroy(&frame_buffer);

    return 0;
}
