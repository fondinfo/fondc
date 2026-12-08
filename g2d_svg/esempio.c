#include "g2d_svg.h"
#include <stdio.h>

static void draw_rings(Point center, float r, int depth) {
    if (depth <= 0 || r < 2.0f) {
        return;
    }
    int shade = 40 + (depth % 5) * 35;
    Color fill = {shade, shade, 220};
    Color black = {0, 0, 0};

    g2d_set_color(fill, 0);
    g2d_draw_circle(center, r);

    g2d_set_color(black, 2);
    g2d_draw_circle(center, r);

    Point left = {center.x - r * 0.5f, center.y};
    Point right = {center.x + r * 0.5f, center.y};
    draw_rings(left, r * 0.45f, depth - 1);
    draw_rings(right, r * 0.45f, depth - 1);
}

int main(void) {
    g2d_init_canvas(500, 500, "esempio.svg");

    Color bg = {245, 245, 245};
    Color black = {0, 0, 0};
    Point origin = {0, 0};
    Point full = {500, 500};
    Point center = {250, 250};
    Point label = {250, 460};

    g2d_set_color(bg, 0);
    g2d_draw_rect(origin, full);

    draw_rings(center, 120.0f, 4);

    g2d_set_color(black, 0);
    g2d_draw_text("g2d_svg -> SVG", label, 20.0f);

    g2d_close_canvas();
    printf("Creato esempio.svg\n");
    return 0;
}
