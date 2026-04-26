#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <signal.h>

#include "linalg.h"
#include "render.h"
#include "util.h"

static void cleanup(void)
{
    cursor_show();
    clear();
}

static void update_winsize(void)
{
    struct winsize win;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);

    width = win.ws_col;
    height = win.ws_row;
}

static void sighandle(int sig)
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

static Shape cube(Vec3f pos)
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

int main(int argc, char** argv)
{
    if (argc > 2)
    {
        fprintf(stderr, "usage: %s [fps]\n", argv[0]);
        return 1;
    }
    const int fps = argc >= 2 ? atoi(argv[1]) : 60;
    const int frame_time_us = 1e6 / fps;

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
        shape_render(copy);

        shape_copy(&copy, &c2);
        shape_rot_x(copy, angle);
        shape_rot_y(copy, angle);
        shape_rot_z(copy, angle);
        shape_render(copy);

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
