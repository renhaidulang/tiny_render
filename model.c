#include "model.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t vertex;
    size_t face;
} VEC3_COUNT;

typedef struct {
    long vertex;
    long face;
} VEC3_POSITION;

#define VERTEX_PATTERN    "v %f %f %f"
#define FACE_PATTERN    "f %hu/%hu/%hu %hu/%hu/%hu %hu/%hu/%hu"

const char *tokens[] = {"v ", "f "};
enum TOKEN {
    T_VERTEX,
    T_FACE,
    T_MAX,
};

static bool
is_token_eq(char *buf, const char *token)
{
    if (token[2] != 0)
        return false;

    if (buf[0] != token[0] || buf[1] != token[1])
        return false;

    return true;
}

static void
vec3_count_and_poistion_get(FILE *file, VEC3_COUNT *count, VEC3_POSITION *pos)
{
    char line[64] = {0};
    char *eof = line;

    while (eof != NULL && !is_token_eq(line, tokens[T_VERTEX])) {
	pos->vertex = ftell(file);
        eof = fgets(line, sizeof(line), file);
    }

    while (eof != NULL && is_token_eq(line, tokens[T_VERTEX])) {
        count->vertex++;
        eof = fgets(line, sizeof(line), file);
    }

    while (eof != NULL && !is_token_eq(line, tokens[T_FACE])) {
        pos->face = ftell(file);
        eof = fgets(line, sizeof(line), file);
    }

    while (eof != NULL && is_token_eq(line, tokens[T_FACE])) {
        count->face++;
        eof = fgets(line, sizeof(line), file);
    }
}

static void
vec3_data_get(FILE *file, long position, char *pattern, size_t count, VEC3 *vertex)
{
    char line[64] = {0};

    fseek(file, position, SEEK_SET);

    for (size_t i = 0; i < count; i++) {
	fgets(line, sizeof(line), file);
        sscanf(line, pattern, &vertex[i].x, &vertex[i].y, &vertex[i].z);
    }
}

static void
vface_data_get(FILE *file, long position, char *pattern, size_t count, VEC3_FACE *face)
{
	char line[64] = {0};

	fseek(file, position, SEEK_SET);

	for (size_t i = 0; i < count; i++) {
		fgets(line, sizeof(line), file);
		sscanf(line, pattern, &face[i].point[VEC3_PI_0].v_index,
				&face[i].point[VEC3_PI_0].vt_index,
				&face[i].point[VEC3_PI_0].vn_index,
				&face[i].point[VEC3_PI_1].v_index,
				&face[i].point[VEC3_PI_1].vt_index,
				&face[i].point[VEC3_PI_1].vn_index,
				&face[i].point[VEC3_PI_2].v_index,
				&face[i].point[VEC3_PI_2].vt_index,
				&face[i].point[VEC3_PI_2].vn_index);
	}
}

static MODEL*
model_create(VEC3_COUNT *count)
{
    MODEL *model = malloc(sizeof(MODEL));
    if (model == NULL)
        goto exit;

    model->vertex = calloc(count->vertex, sizeof(VEC3));
    if (model->vertex == NULL)
        goto free_model;

    model->face = calloc(count->face, sizeof(VEC3_FACE));
    if (model->face == NULL)
        goto free_vertex;

    model->vertex_count = count->vertex;
    model->face_count = count->face;

    return model;

free_vertex:
    free(model->vertex);
free_model:
    free(model);
exit:
    return NULL;
}

MODEL *
model_create_from_wavefront(const char *file_name)
{
    FILE *file = fopen(file_name, "r");
    if (file == NULL)
        goto exit;

    VEC3_COUNT count = {0};
    VEC3_POSITION position = {0};
    vec3_count_and_poistion_get(file, &count, &position);

    MODEL *model = model_create(&count);
    if (model == NULL)
        goto close_file;

    vec3_data_get(file, position.vertex, VERTEX_PATTERN, count.vertex, model->vertex);
    vface_data_get(file, position.face, FACE_PATTERN, count.face, model->face);

    fclose(file);
    return model;

close_file:
    fclose(file);
exit:
    return NULL;
}

void
model_destroy(MODEL *model)
{
    free(model->vertex);
    free(model->face);
    free(model);
}

VEC3*
model_get_vertex(MODEL *model, size_t index)
{
    return &model->vertex[index];
}

VEC3*
model_get_vertex_from_face(MODEL *model, size_t face_index, VEC3_PI index)
{
	uint16_t id = model->face[face_index].point[index].v_index;
	// The obj index is from 1
	return &model->vertex[id - 1];
}
