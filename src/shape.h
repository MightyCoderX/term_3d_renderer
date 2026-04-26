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

void shape_translate_x(Shape s, float dx);
void shape_translate_y(Shape s, float dy);
void shape_translate_z(Shape s, float dz);
void shape_translate(Shape s, Vec3f dr);

void shape_scale_x(Shape s, float dx);
void shape_scale_y(Shape s, float dy);
void shape_scale_z(Shape s, float dz);
void shape_scale_xyz(Shape sh, float sx, float sy, float sz);
void shape_scale(Shape sh, float s);

void shape_rot_x(Shape s, float ax);
void shape_rot_y(Shape s, float ay);
void shape_rot_z(Shape s, float az);

#define transformations \
    X(translate, x)     \
    X(translate, y)     \
    X(translate, z)     \
    X(scale, x)         \
    X(scale, y)         \
    X(scale, z)

#define rotations \
    X(x)          \
    X(y)          \
    X(z)

#endif // !SHAPE_H_
