#ifndef RENDER_H_
#define RENDER_H_
#include <stddef.h>

#include "linalg.h"
#include "shape.h"

#define ANSI_HIDECUR "\033[?25l"
#define ANSI_SHOWCUR "\033[?25h"
#define ANSI_CLRSCRN "\033[H\033[J"
#define writeansi(ansi_code) write(1, ansi_code, sizeof(ansi_code) - 1)

#define cursor_hide() writeansi(ANSI_HIDECUR)
#define cursor_show() writeansi(ANSI_SHOWCUR)
#define clear() writeansi(ANSI_CLRSCRN)
#define moveto(x, y) printf("\033[%d;%dH", (int)(y) + 1, (int)(x) + 1)
#define print_at(x, y, fmt, ...) \
    moveto((x), (y));            \
    printf(fmt, ##__VA_ARGS__)

#define RED "\033[31m"
#define RESET "\033[0m"

#define stroke(color) writeansi(color)

extern float width, height;

Vec2f screen(float x, float y);
Vec2f screenp(Vec2f p);

void pointf(float x, float y);
void pointp(Vec2f p);

void linef(float x1, float y1, float x2, float y2);
void linep(Vec2f p1, Vec2f p2);

void circlef(float cx, float cy, float r);
void circlep(Vec2f p, float r);

void torus(float cx, float cy, float ir, float tr);

void shape_render(Shape s);

#endif // !RENDER_H_
