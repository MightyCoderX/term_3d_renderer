#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <sys/ioctl.h>
#include <unistd.h>
#include <signal.h>

#define FPS 60
const int delta_time_us = 1000000 / FPS;

#define cursor_hide() printf("\033[?25l")
#define cursor_show() printf("\033[?25h")
#define clear() printf("\033[H\033[J")
#define moveto(x, y) printf("\033[%d;%dH", (int)(y), (int)(x))
#define print_at(x, y, fmt, ...) \
    moveto((x), (y));            \
    printf(fmt, ##__VA_ARGS__)

#define RED "\033[31m"
#define RESET "\033[0m"

#define stroke(color) printf("%s", color)

struct winsize win;
float width, height;

typedef struct {
    float x;
    float y;
} Point2D;

typedef struct {
    float x;
    float y;
    float z;
} Point3D;

char* p2d_to_str(Point2D p)
{
    const char* fmt = "(%.2f %.2f)\n";
    char* str = malloc(32);
    int len = snprintf(str, 32, fmt, p.x, p.y);
    snprintf(str, len, fmt, p.x, p.y);

    return str;
}

Point2D screen(float x, float y)
{
    float sy = (-y + 1) / 2.0f * height;
    float sx = (x + 1) / 2.0f * width;

    return (Point2D) { sx, sy };
}

Point2D screenp(Point2D p)
{
    return screen(p.x, p.y);
}

void pointf(float x, float y)
{
    Point2D p2d = screen(x, y);
    printf("\033[%d;%dH%c", (int)round(p2d.y), (int)round(p2d.x), '#');
}

void pointp(Point2D p)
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

void linep(Point2D p1, Point2D p2)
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

void circlep(Point2D p, float r)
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

Point2D project(Point3D p)
{
    return (Point2D) {
        .x = p.x / p.z,
        .y = p.y / p.z,
    };
}

Point3D translate_z(Point3D p, float dz)
{
    p.z += dz;
    return p;
}

Point3D rotate_x(Point3D p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float y = p.y;
    float z = p.z;
    p.y = y * c - z * s;
    p.z = y * s + z * c;
    return p;
}

Point3D rotate_y(Point3D p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float x = p.x;
    float z = p.z;
    p.x = x * c + z * s;
    p.z = -x * s + z * c;
    return p;
}

Point3D rotate_z(Point3D p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    float x = p.x;
    float y = p.y;
    p.x = x * c - y * s;
    p.y = x * s + y * c;
    return p;
}

void cleanup(void)
{
    cursor_show();
}

void sighandle(int sig)
{
    (void)sig;
    cleanup();
    clear();
    exit(0);
}

#define VERTEX_COUNT 8
Point3D vertexes[VERTEX_COUNT] = {
    {  0.5,  0.5, -0.5 },
    {  0.5, -0.5, -0.5 },
    { -0.5, -0.5, -0.5 },
    { -0.5,  0.5, -0.5 },

    {  0.5,  0.5,  0.5 },
    {  0.5, -0.5,  0.5 },
    { -0.5, -0.5,  0.5 },
    { -0.5,  0.5,  0.5 },
};

#define EDGE_COUNT 12
int edges[EDGE_COUNT][4] = {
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

int main(void)
{
    printf("%d us\n", delta_time_us);
    atexit(cleanup);
    signal(SIGINT, sighandle);

    cursor_hide();

    float dz = 2;
    float angle = 0;
    while (1)
    {
        clear();
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);

        width = win.ws_col;
        height = win.ws_row;

        for (int i = 0; i < EDGE_COUNT; i++)
        {
            Point3D p3d1 = vertexes[edges[i][0]];
            p3d1 = rotate_x(p3d1, angle);
            p3d1 = rotate_y(p3d1, angle);
            p3d1 = rotate_z(p3d1, angle);
            p3d1 = translate_z(p3d1, dz);

            Point3D p3d2 = vertexes[edges[i][1]];
            p3d2 = rotate_x(p3d2, angle);
            p3d2 = rotate_y(p3d2, angle);
            p3d2 = rotate_z(p3d2, angle);
            p3d2 = translate_z(p3d2, dz);

            Point2D p2d1 = project(p3d1);
            Point2D p2d2 = project(p3d2);
            linep(p2d1, p2d2);
        }

        // circlef(-0.5, 0.5, 0.2);

        // TODO: Optimize
        // torus(0, 0, 0.25, 0.5);

        angle += M_PI / (FPS * 3 * 0.5);
        if (angle > 2 * M_PI)
        {
            angle = 0;
        }
        // dz += 0.01;
        // if (dz > 2)
        // {
        //     dz = 0;
        // }
        fflush(stdout);
        usleep(delta_time_us);
    }
    return 0;
}
