#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <signal.h>

#define FPS 60
const int frame_time_us = 1e6 / FPS;

#define ANSI_HIDECUR "\033[?25l"
#define ANSI_SHOWCUR "\033[?25h"
#define ANSI_CLRSCRN "\033[H\033[J"
#define writeansi(ansi_code) write(1, ansi_code, sizeof(ansi_code) - 1)

#define cursor_hide() writeansi(ANSI_HIDECUR)
#define cursor_show() writeansi(ANSI_SHOWCUR)
#define clear() writeansi(ANSI_CLRSCRN)
#define moveto(x, y) printf("\033[%d;%dH", (int)(y), (int)(x))
#define print_at(x, y, fmt, ...) \
    moveto((x), (y));            \
    printf(fmt, ##__VA_ARGS__)

#define RED "\033[31m"
#define RESET "\033[0m"

#define stroke(color) writeansi(color)

#define arrlen(arr) sizeof(arr) / sizeof(arr[0])

struct winsize win;
float width, height;

typedef struct {
    float x;
    float y;
} Vec2f;

Vec2f vec2f(float x, float y)
{
    return (Vec2f) { x, y };
}

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;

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

char* p2d_to_str(Vec2f p)
{
    const char* fmt = "(%.2f %.2f)\n";
    char* str = malloc(32);
    int len = snprintf(str, 32, fmt, p.x, p.y);
    snprintf(str, len, fmt, p.x, p.y);

    return str;
}

Vec2f screen(float x, float y)
{
    float sy = (-y + 1) / 2.0f * height;
    float sx = (x + 1) / 2.0f * width;

    return (Vec2f) { sx, sy };
}

Vec2f screenp(Vec2f p)
{
    return screen(p.x, p.y);
}

void pointf(float x, float y)
{
    Vec2f p2d = screen(x, y);
    printf("\033[%d;%dH%c", (int)round(p2d.y), (int)round(p2d.x), '#');
}

void pointp(Vec2f p)
{
    pointf(p.x, p.y);
}

void swap(float* a, float* b)
{
    float tmp = *a;
    *a = *b;
    *b = tmp;
}

void linef(float x1, float y1, float x2, float y2)
{
    // y - y1 = m * (x - x1)
    // y = y1 + (x - x1) * m

    float dx = fabsf(x2 - x1);
    float dy = fabsf(y2 - y1);

    if (dx == 0)
    {
        // fprintf(stderr, "vertical (%f, %f) -> (%f, %f)\n", x1, y1, x2, y2);
        if (y2 < y1)
        {
            swap(&x1, &x2);
            swap(&y1, &y2);
        }
        float y = y1;
        while (y <= y2)
        {
            pointf(x1, y);
            y += 1.0 / height;
        }
        return;
    }

    if (dx >= dy)
    {
        if (x2 < x1)
        {
            swap(&x1, &x2);
            swap(&y1, &y2);
        }
        float m = (y2 - y1) / (x2 - x1);

        float x = x1;
        while (x <= x2)
        {
            float y = y1 + (x - x1) * m;
            pointf(x, y);

            x += 2 / width;
        }
    }
    else
    {
        if (y2 < y1)
        {
            swap(&x1, &x2);
            swap(&y1, &y2);
        }
        float m = (y2 - y1) / (x2 - x1);

        float y = y1;
        while (y <= y2)
        {
            float x = x1 + (y - y1) / m;
            pointf(x, y);

            y += 1.0 / height;
        }
    }
}

void linep(Vec2f p1, Vec2f p2)
{
    linef(p1.x, p1.y, p2.x, p2.y);
}

void circlef(float cx, float cy, float r)
{
    for (float i = 0; i < 2 * M_PI; i += M_PI / 90)
    {
        float x = cx + cos(i) * r;
        float y = cy + sin(i) * r;
        pointf(x, y);
    }
}

void circlep(Vec2f p, float r)
{
    circlef(p.x, p.y, r);
}

void torus(float cx, float cy, float ir, float tr)
{
    for (float i = 0; i < 2 * M_PI; i += M_PI / 90)
    {
        float tx = cx + cos(i) * ir;
        float ty = cy + sin(i) * ir;
        circlef(tx, ty, tr);
    }
}

Vec2f project(Vec3f p)
{
    return (Vec2f) {
        .x = p.x / p.z,
        .y = p.y / p.z,
    };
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

void cleanup(void)
{
    cursor_show();
    clear();
}

void update_winsize()
{
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);

    width = win.ws_col;
    height = win.ws_row;
}

void sighandle(int sig)
{
    switch (sig)
    {
    case SIGWINCH:
        update_winsize();
        break;
    case SIGABRT:
        cleanup();
        _exit(1);
        break;
    case SIGTERM: // fall-through intended
    case SIGHUP:
    case SIGINT:
        exit(0);
        break;
    }
}

typedef struct {
    int x;
    int y;
} Vec2i;

Vec2i vec2i(int x, int y)
{
    return (Vec2i) { x, y };
}

typedef struct {
    Vec3f* vertexes;
    size_t vertex_count;
    size_t edge_count;
    Vec2i* edges;
    Vec3f pos;
} Shape;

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

void shape_apply_function(Shape s, float value, Vec3f (*func)(Vec3f, float))
{
    for (size_t i = 0; i < s.vertex_count; i++)
    {
        Vec3f ver = s.vertexes[i];
        ver = func(ver, value);
        s.vertexes[i] = ver;
    }
}

void shape_translate_x(Shape s, float dx)
{
    shape_apply_function(s, dx, translate_x);
}

void shape_translate_y(Shape s, float dy)
{
    shape_apply_function(s, dy, translate_y);
}

void shape_translate_z(Shape s, float dz)
{
    shape_apply_function(s, dz, translate_z);
}

void shape_translate(Shape s, Vec3f dr)
{
    shape_translate_x(s, dr.x);
    shape_translate_y(s, dr.y);
    shape_translate_z(s, dr.z);
}

void shape_rot_x(Shape s, float angle)
{
    shape_translate(s, vec3f_scale(s.pos, -1));
    shape_apply_function(s, angle, rotate_x);
    shape_translate(s, s.pos);
}

void shape_rot_y(Shape s, float angle)
{
    shape_translate(s, vec3f_scale(s.pos, -1));
    shape_apply_function(s, angle, rotate_y);
    shape_translate(s, s.pos);
}

void shape_rot_z(Shape s, float angle)
{
    shape_translate(s, vec3f_scale(s.pos, -1));
    shape_apply_function(s, angle, rotate_z);
    shape_translate(s, s.pos);
}

void shape_scale_x(Shape sh, float sx)
{
    shape_apply_function(sh, sx, scale_x);
}

void shape_scale_y(Shape sh, float sy)
{
    shape_apply_function(sh, sy, scale_y);
}

void shape_scale_z(Shape sh, float sz)
{
    shape_apply_function(sh, sz, scale_z);
}

void shape_scale_xyz(Shape sh, float sx, float sy, float sz)
{
    shape_scale_x(sh, sx);
    shape_scale_y(sh, sy);
    shape_scale_z(sh, sz);
}

Shape cube(Vec3f pos)
{
    Vec3f vertexes[] = {
        {  0.5,  0.5, -0.5 },
        {  0.5, -0.5, -0.5 },
        { -0.5, -0.5, -0.5 },
        { -0.5,  0.5, -0.5 },

        {  0.5,  0.5,  0.5 },
        {  0.5, -0.5,  0.5 },
        { -0.5, -0.5,  0.5 },
        { -0.5,  0.5,  0.5 },
    };

    Vec2i edges[12] = {
        { 0, 1 },
        { 1, 2 },
        { 2, 3 },
        { 3, 0 },

        { 4, 5 },
        { 5, 6 },
        { 6, 7 },
        { 7, 4 },

        { 0, 4 },
        { 1, 5 },
        { 2, 6 },
        { 3, 7 },
    };
    Shape shape = {
        .vertexes = malloc(sizeof(vertexes)),
        .vertex_count = arrlen(vertexes),
        .edges = malloc(sizeof(edges)),
        .edge_count = arrlen(edges),
        .pos = pos,
    };

    memcpy(shape.vertexes, vertexes, sizeof(vertexes));
    memcpy(shape.edges, edges, sizeof(edges));
    shape_translate(shape, pos);

    return shape;
}

void draw_shape(Shape s)
{
    for (size_t i = 0; i < s.edge_count; i++)
    {
        Vec3f p3d1 = s.vertexes[s.edges[i].x];
        Vec3f p3d2 = s.vertexes[s.edges[i].y];
        Vec2f p2d1 = project(p3d1);
        Vec2f p2d2 = project(p3d2);
        linep(p2d1, p2d2);
    }
}

int main(void)
{
    printf("%d us\n", frame_time_us);
    atexit(cleanup);
    signal(SIGINT, sighandle);
    signal(SIGTERM, sighandle);
    signal(SIGHUP, sighandle);
    signal(SIGABRT, sighandle);
    signal(SIGWINCH, sighandle);
    update_winsize();

    cursor_hide();

    Shape c1 = cube(vec3f(-0.75, 0.5, 2.5));
    Shape c2 = cube(vec3f(0.75, 0.5, 2));
    // Shape floor = cube(vec3f(0, -9, 3));
    // shape_scale_xyz(floor, 2, 0.1, 2);
    // shape_rot_x(floor, -M_PI / 7);

    float angle = 0;
    float dt = 1;
    while (1)
    {
        struct timespec start;
        clock_gettime(CLOCK_MONOTONIC, &start);

        clear();
        // draw_shape(floor);

        Shape copy;

        shape_copy(&copy, &c1);
        shape_rot_x(copy, angle);
        shape_rot_y(copy, angle);
        shape_rot_z(copy, angle);
        draw_shape(copy);

        shape_copy(&copy, &c2);
        shape_rot_x(copy, angle);
        shape_rot_y(copy, angle);
        shape_rot_z(copy, angle);
        draw_shape(copy);

        shape_free(copy);
        // circlef(-0.5, 0.5, 0.2);

        // TODO: Optimize
        // torus(0, 0, 0.25, 0.5);

        angle += (M_PI / 2) * dt;
        if (angle > 2 * M_PI)
        {
            angle = 0;
        }

        struct timespec end;
        clock_gettime(CLOCK_MONOTONIC, &end);

        float elapsed_ns =
            (end.tv_nsec - start.tv_nsec) + (end.tv_sec - start.tv_sec) * 1e9;
        float elapsed_us = elapsed_ns / 1000;

        print_at(0, 0, "%.2f FPS", 1 / dt);
        fflush(stdout);
        if (elapsed_us < frame_time_us)
        {
            usleep(frame_time_us - elapsed_us);
        }

        clock_gettime(CLOCK_MONOTONIC, &end);
        dt = (end.tv_nsec - start.tv_nsec) / 1e9 + (end.tv_sec - start.tv_sec);
    }
    return 0;
}
