#include <stdlib.h>
#include <string.h>

#include "shape.h"

void shape_init(Shape* s, size_t vertex_count, size_t edge_count)
{
    s->vertexes = malloc(vertex_count * sizeof(Vec3f));
    s->vertex_count = vertex_count;
    s->edges = malloc(edge_count * sizeof(Vec2i));
    s->edge_count = edge_count;
    s->pos = vec3f(0, 0, 0);
}

void shape_free(Shape s)
{
    free(s.vertexes);
    free(s.edges);
}

Shape shape_from_arrays(Vec3f* vertexes, size_t vertex_count, Vec2i* edges,
    size_t edge_count)
{
    Shape s;
    shape_init(&s, vertex_count, edge_count);
    memcpy(s.vertexes, vertexes, s.vertex_count * sizeof(Vec3f));
    memcpy(s.edges, edges, s.edge_count * sizeof(Vec2i));

    return s;
}

void shape_copy(Shape* dst, const Shape* src)
{
    shape_init(dst, src->vertex_count, src->edge_count);
    memcpy(dst->vertexes, src->vertexes, src->vertex_count * sizeof(Vec3f));
    memcpy(dst->edges, src->edges, src->edge_count * sizeof(Vec2i));
    dst->pos = src->pos;
}

void shape_transf_vertexes(Shape s, float value, Vec3f (*func)(Vec3f, float))
{
    for (size_t i = 0; i < s.vertex_count; i++)
    {
        Vec3f ver = s.vertexes[i];
        ver = func(ver, value);
        s.vertexes[i] = ver;
    }
}

void shape_translate(Shape s, Vec3f dr)
{
    shape_translate_x(s, dr.x);
    shape_translate_y(s, dr.y);
    shape_translate_z(s, dr.z);
}

void lol(void)
{
    return;
}

void shape_scale_xyz(Shape sh, float sx, float sy, float sz)
{
    shape_scale_x(sh, sx);
    shape_scale_y(sh, sy);
    shape_scale_z(sh, sz);
}

void shape_scale(Shape sh, float s)
{
    shape_scale_xyz(sh, s, s, s);
}

// clang-format off
#define X(transf, axis)                                     \
    void shape_##transf##_##axis(Shape s, float d##axis)    \
    {                                                       \
        shape_transf_vertexes(s, d##axis, transf##_##axis); \
    }
transformations
#undef X

#define X(axis)                                           \
    void shape_rot_##axis(Shape s, float a##axis)         \
    {                                                     \
        shape_translate(s, scale(s.pos, -1));       \
        shape_transf_vertexes(s, a##axis, rotate_##axis); \
        shape_translate(s, s.pos);                        \
    }
rotations
#undef X
