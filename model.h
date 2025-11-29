#ifndef _MODEL_H_
#define _MODEL_H_

#include <stddef.h>
#include <stdint.h>

#include "vec3.h"

struct face_node {
	uint16_t v_index;
	uint16_t vt_index;
	uint16_t vn_index;
};

typedef enum {
	VEC3_PI_0,
	VEC3_PI_1,
	VEC3_PI_2,
	VEC3_PT_MAX
} VEC3_PI;

typedef struct {
	struct face_node point[VEC3_PT_MAX];
} VEC3_FACE;

typedef struct {
    VEC3 *vertex;
    VEC3_FACE *face;
    size_t vertex_count;
    size_t face_count;
} MODEL;

MODEL *model_create_from_wavefront(const char *file_name);
void model_destroy(MODEL *model);

VEC3* model_get_vertex(MODEL *model, size_t index);
VEC3* model_get_vertex_from_face(MODEL *model, size_t face_index, VEC3_PI index);

#endif /* _MODEL_H_ */
