#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "linalg.h"

Vec2i vec2i(int x, int y)
{
    return (Vec2i) { x, y };
}

Vec2f vec2f(float x, float y)
{
    return (Vec2f) { x, y };
}

char* vec2f_to_str(Vec2f p)
{
    const char* fmt = "(%.2f %.2f)\n";
    char* str = malloc(32);
    int len = snprintf(str, 32, fmt, p.x, p.y);
    snprintf(str, len, fmt, p.x, p.y);

    return str;
}

Vec3f vec3f(float x, float y, float z)
{
    return (Vec3f) { x, y, z };
}

Vec3f vec3f_scale(Vec3f v, float s)
{
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

Vec3f translate_x(Vec3f p, float dx)
{
    p.x += dx;
    return p;
}

Vec3f translate_y(Vec3f p, float dy)
{
    p.y += dy;
    return p;
}

Vec3f translate_z(Vec3f p, float dz)
{
    p.z += dz;
    return p;
}

Vec3f rotate_x(Vec3f p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float y = p.y;
    float z = p.z;
    p.y = y * c - z * s;
    p.z = y * s + z * c;
    return p;
}

Vec3f rotate_y(Vec3f p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float x = p.x;
    float z = p.z;
    p.x = x * c + z * s;
    p.z = -x * s + z * c;
    return p;
}

Vec3f rotate_z(Vec3f p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float x = p.x;
    float y = p.y;
    p.x = x * c - y * s;
    p.y = x * s + y * c;
    return p;
}

Vec3f scale_x(Vec3f p, float sx)
{
    p.x *= sx;
    return p;
}

Vec3f scale_y(Vec3f p, float sy)
{
    p.y *= sy;
    return p;
}

Vec3f scale_z(Vec3f p, float sz)
{
    p.z *= sz;
    return p;
}
Vec2f project(Vec3f p)
{
    return (Vec2f) {
        .x = p.x / p.z,
        .y = p.y / p.z,
    };
}
