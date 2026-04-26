#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <errno.h>

#include "linalg.h"
#include "render.h"
#include "shape.h"
#include "util.h"

struct termios prev_term_conf;
static void setup_term(void)
{
    struct termios new_term_conf;
    tcgetattr(STDIN_FILENO, &new_term_conf);

    prev_term_conf = new_term_conf;

    // disable input echo and put terminal in non-canonical mode
    // to get input immediately
    new_term_conf.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term_conf);

    int res = fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);

    if (res < 0)
    {
        perror("fcntl");
        exit(1);
    }
}

static void cleanup(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &prev_term_conf);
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

typedef enum {
    ARROW_UP,
    ARROW_DOWN,
    ARROW_LEFT,
    ARROW_RIGHT,
} ArrowKey;

static ArrowKey arrow;
static char get_key(void)
{
    char c;
    int br = read(STDIN_FILENO, &c, 1);

    if (br < 0)
    {
        if (errno != EAGAIN)
        {
            perror("read");
        }
        return -1;
    }

    if (c == '\033')
    {
        char escape[2];
        int br = read(STDIN_FILENO, &escape, 2);
        if (br < 0)
        {
            perror("read");
            return -1;
        }

        if (escape[0] != '[') return -1;

        switch (escape[1])
        {
        case 'A':
            arrow = ARROW_UP;
            break;
        case 'B':
            arrow = ARROW_DOWN;
            break;
        case 'C':
            arrow = ARROW_RIGHT;
            break;
        case 'D':
            arrow = ARROW_LEFT;
            break;
        }
    }

    return c;
}

ArrowKey get_arrow(void)
{
    ArrowKey val = arrow;
    arrow = -1;

    return val;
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

    atexit(cleanup);
    signal(SIGINT, sighandle);
    signal(SIGTERM, sighandle);
    signal(SIGHUP, sighandle);
    signal(SIGABRT, sighandle);
    signal(SIGWINCH, sighandle);

    update_winsize();
    setup_term();

    cursor_hide();

    Shape c1 = cube(vec3f(0, 0, 2));
    // Shape floor = cube(vec3f(0, -9, 3));
    // shape_scale_xyz(floor, 2, 0.1, 2);
    // shape_rot_x(floor, -M_PI / 7);

    float ax = 0;
    float ay = 0;
    float az = 0;
    float dt = 1;
    bool autorotate = true;
    while (1)
    {
        struct timespec start;
        clock_gettime(CLOCK_MONOTONIC, &start);

        clear();

        print_at(0, 1, "autorotate: %d", autorotate);
        if (get_key() == 'a')
        {
            ax = 0;
            ay = 0;
            az = 0;
            autorotate = !autorotate;
        }

        float incr = M_PI / 90;
        switch (get_arrow())
        {
        case ARROW_UP:
            ax += incr;
            break;
        case ARROW_DOWN:
            ax += -incr;
            break;
        case ARROW_LEFT:
            ay += incr;
            break;
        case ARROW_RIGHT:
            ay += -incr;
            break;
        }

        print_at(0, 3, "angle: x = %.2f, y = %.2f", ax, ay);

        // draw_shape(floor);

        circlef(0, 0, 0.6);

        Shape copy;
        shape_copy(&copy, &c1);
        shape_rot_x(copy, ax);
        shape_rot_y(copy, ay);
        shape_rot_z(copy, az);
        shape_render(copy);

        shape_free(copy);
        // circlef(-0.5, 0.5, 0.2);

        // TODO: Optimize
        // torus(0, 0, 0.25, 0.5);

        if (autorotate)
        {
            ax += (M_PI / 2) * dt;
            if (ax > 2 * M_PI)
            {
                ax = 0;
            }

            ay += (M_PI / 2) * dt;
            if (ay > 2 * M_PI)
            {
                ay = 0;
            }

            az += (M_PI / 2) * dt;
            if (az > 2 * M_PI)
            {
                az = 0;
            }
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
