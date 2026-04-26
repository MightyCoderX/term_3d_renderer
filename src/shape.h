#ifndef SHAPE_H_
#define SHAPE_H_
#include <stddef.h>

#include "linalg.h"

typedef struct {
    Vec3f* vertexes;
    size_t vertex_count;
    size_t edge_count;
    Vec2i* edges;
    Vec3f pos;
} Shape;

void shape_init(Shape* s, size_t vertex_count, size_t edge_count);
void shape_free(Shape s);
void shape_copy(Shape* dst, const Shape* src);

Shape shape_from_arrays(Vec3f* vertexes, size_t vertex_count, Vec2i* edges,
    size_t edge_count);

void shape_transf_vertexes(Shape s, float value, Vec3f (*func)(Vec3f, float));

void shape_translate(Shape s, Vec3f dr);
void shape_scale_xyz(Shape sh, float sx, float sy, float sz);
void shape_scale(Shape sh, float s);

// clang-format off
#define transformations \
    X(translate, x)     \
    X(translate, y)     \
    X(translate, z)     \
    X(scale, x)         \
    X(scale, y)         \
    X(scale, z)

#define X(transf, axis) void shape_##transf##_##axis(Shape s, float d##axis);
transformations
#undef X

#define rotations \
    X(x)          \
    X(y)          \
    X(z)

#define X(axis) void shape_rot_##axis(Shape s, float a##axis);
rotations
#undef X
#endif // !SHAPE_H_
