#include "tga_image.h"
#include "model.h"
#include "vec2.h"

#include <stdio.h>
#include <stdlib.h>

TGA_color white  = {.bgra = {255, 255, 255, 255}, TGA_FORMAT_RGB};
TGA_color green  = {.bgra = {0, 255, 0, 255}, TGA_FORMAT_RGB};
TGA_color red    = {.bgra = {0, 0, 255, 255}, TGA_FORMAT_RGB};
TGA_color blue   = {.bgra = {255, 128, 64, 255}, TGA_FORMAT_RGB};
TGA_color yellow = {.bgra = {0, 200, 255, 255}, TGA_FORMAT_RGB};

const uint32_t width  = 800;
const uint32_t height = 800;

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

    if (ax == bx) {
        for (int y = ay; y <= by; y++)
            TGA_image_set(image, ax, y, color);
        return;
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

// 将[-1, 1]的三位坐标系映射到[0, width]和[0, height]的二维坐标系
static VEC2
project_3d_to_2d(VEC3 *input)
{
    return (VEC2){(input->x + 1.0) * width  / 2.0, (input->y + 1.0) * height / 2.0};
}

int
main(int argc, char** argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_obj_file>\n", argv[0]);
        return 1;
    }

    MODEL *model = model_create_from_wavefront(argv[1]);
    if (model == NULL) {
        fprintf(stderr, "Failed to create model from wavefront file %s\n", argv[1]);
        return 1;
    }

     TGA_image frame_buffer;
     if (!TGA_image_create(width, height, TGA_FORMAT_RGB, &frame_buffer))
         goto model_destory;

     for (size_t i = 0; i < model->face_count; i++) {
         VEC3 *vertex_1 = model_get_vertex_from_face(model, i, 0);
         VEC3 *vertex_2 = model_get_vertex_from_face(model, i, 1);
         VEC3 *vertex_3 = model_get_vertex_from_face(model, i, 2);

         VEC2 a = project_3d_to_2d(vertex_1);
         VEC2 b = project_3d_to_2d(vertex_2);
         VEC2 c = project_3d_to_2d(vertex_3);

         line(a.x, a.y, b.x, b.y, &frame_buffer, &red);
         line(b.x, b.y, c.x, c.y, &frame_buffer, &red);
         line(c.x, c.y, a.x, a.y, &frame_buffer, &red);
     }

     for (size_t i = 0; i < model->vertex_count; i++) {
         VEC3 *vertex = model_get_vertex(model, i);
         VEC2 a = project_3d_to_2d(vertex);
         TGA_image_set(&frame_buffer, a.x, a.y, &white);
     }

     TGA_image_write_to_file("framebuffer.tga", &frame_buffer);

     TGA_image_destroy(&frame_buffer);

    model_destroy(model);
    return 0;

model_destory:
    model_destroy(model);

    return 1;
}
