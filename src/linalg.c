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
    if (str == NULL)
    {
        perror("malloc failed, buy more ram");
        exit(1);
    }
    int len = snprintf(str, 32, fmt, p.x, p.y);
    char* new_str = realloc(str, len + 1);
    if (new_str == NULL)
    {
        perror("realloc failed, buy more ram");
        exit(1);
    }
    snprintf(new_str, len + 1, fmt, p.x, p.y);

    return new_str;
}

Vec3f vec3f(float x, float y, float z)
{
    return (Vec3f) { x, y, z };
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

Vec3f translate_xyz(Vec3f p, float dx, float dy, float dz)
{
    p = translate_x(p, dx);
    p = translate_y(p, dy);
    p = translate_z(p, dz);
    return p;
}

Vec3f translate_vec(Vec3f p, Vec3f dr)
{
    return translate_xyz(p, dr.x, dr.y, dr.z);
}

Vec3f translate(Vec3f p, float dr)
{
    return translate_xyz(p, dr, dr, dr);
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

Vec3f rotate_xyz(Vec3f p, float ax, float ay, float az)
{
    p = rotate_x(p, ax);
    p = rotate_y(p, ay);
    p = rotate_z(p, az);

    return p;
}

Vec3f rotate_vec(Vec3f p, Vec3f dr)
{
    return rotate_xyz(p, dr.x, dr.y, dr.z);
}

Vec3f rotate(Vec3f p, float angle)
{
    return rotate_xyz(p, angle, angle, angle);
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

Vec3f scale_xyz(Vec3f p, float sx, float sy, float sz)
{
    p = scale_x(p, sx);
    p = scale_y(p, sy);
    p = scale_z(p, sz);

    return p;
}

Vec3f scale_vec(Vec3f p, Vec3f s)
{
    return scale_xyz(p, s.x, s.y, s.z);
}

Vec3f scale(Vec3f p, float s)
{
    return scale_xyz(p, s, s, s);
}

Vec2f project(Vec3f p)
{
    return (Vec2f) {
        .x = p.x / p.z,
        .y = p.y / p.z,
    };
}
