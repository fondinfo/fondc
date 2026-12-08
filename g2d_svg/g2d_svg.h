#ifndef G2D_SVG_H
#define G2D_SVG_H

#define G2D_MAX_POINTS 64

typedef struct {
    float x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void g2d_init_canvas(Point size, const char filename[]);
void g2d_set_color(Color c, int width);

void g2d_draw_line(Point p1, Point p2);
void g2d_draw_rect(Point pos, Point size);
void g2d_draw_circle(Point center, float radius);
void g2d_draw_polygon(const Point pts[], int n);
void g2d_draw_text(const char text[], Point center, float size);

void g2d_close_canvas(void);

#endif
