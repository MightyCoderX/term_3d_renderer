#ifndef LINALG_H_
#define LINALG_H_

typedef struct {
    int x;
    int y;
} Vec2i;

Vec2i vec2i(int x, int y);

typedef struct {
    float x;
    float y;
} Vec2f;

Vec2f vec2f(float x, float y);
char* vec2f_to_str(Vec2f p);

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;

Vec3f vec3f(float x, float y, float z);

Vec3f translate_x(Vec3f p, float dx);
Vec3f translate_y(Vec3f p, float dy);
Vec3f translate_z(Vec3f p, float dz);
Vec3f translate_xyz(Vec3f p, float dx, float dy, float dz);
Vec3f translate_vec(Vec3f p, Vec3f dr);
Vec3f translate(Vec3f p, float dr);

Vec3f rotate_x(Vec3f p, float ax);
Vec3f rotate_y(Vec3f p, float ay);
Vec3f rotate_z(Vec3f p, float az);
Vec3f rotate_xyz(Vec3f p, float ax, float ay, float az);
Vec3f rotate_vec(Vec3f p, Vec3f dr);
Vec3f rotate(Vec3f p, float angle);

Vec3f scale_x(Vec3f p, float sx);
Vec3f scale_y(Vec3f p, float sy);
Vec3f scale_z(Vec3f p, float sz);
Vec3f scale_xyz(Vec3f p, float sx, float sy, float sz);
Vec3f scale_vec(Vec3f p, Vec3f s);
Vec3f scale(Vec3f p, float s);

Vec2f project(Vec3f p);

#endif // !LINALG_H_
