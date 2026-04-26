#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "render.h"
#include "linalg.h"
#include "util.h"

float width = 1;
float height = 1;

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
    printf("\033[%d;%dH%c", (int)round(p2d.y) + 1, (int)round(p2d.x) + 1, '#');
}

void pointp(Vec2f p)
{
    pointf(p.x, p.y);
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

void shape_render(Shape s)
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
