#include "g2d_svg.h"
#include <stdio.h>
#include <string.h>

static FILE *out_file = NULL;
static int owns_file = 0;

static Color cur_color = {0, 0, 0};
static int cur_width = 0;

static int clamp_byte(int v) {
    if (v < 0) {
        return 0;
    }
    if (v > 255) {
        return 255;
    }
    return v;
}

static void write_shape_style(FILE *f) {
    if (cur_width <= 0) {
        fprintf(f, "fill=\"rgb(%d,%d,%d)\" stroke=\"none\"",
                cur_color.r, cur_color.g, cur_color.b);
    } else {
        fprintf(f, "fill=\"none\" stroke=\"rgb(%d,%d,%d)\" stroke-width=\"%d\"",
                cur_color.r, cur_color.g, cur_color.b, cur_width);
    }
}

static void write_svg_text(FILE *f, const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        if (c == '&') {
            fputs("&amp;", f);
        } else if (c == '<') {
            fputs("&lt;", f);
        } else if (c == '>') {
            fputs("&gt;", f);
        } else if (c == '"') {
            fputs("&#34;", f);
        } else if (c == '\'') {
            fputs("&#39;", f);
        } else if (c != '\n' && c != '\r') {
            fputc(c, f);
        }
    }
}

void g2d_init_canvas(Point size, const char filename[]) {
    g2d_close_canvas();

    if (filename == NULL || strcmp(filename, "-") == 0 || filename[0] == '\0') {
        out_file = stdout;
        owns_file = 0;
    } else {
        out_file = fopen(filename, "w");
        owns_file = (out_file != NULL) ? 1 : 0;
    }

    if (out_file != NULL) {
        int w = (int) size.x;
        int h = (int) size.y;
        fprintf(out_file,
                "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n",
                w, h, w, h);
        fflush(out_file);
    }
}

void g2d_set_color(Color c, int width) {
    cur_color.r = clamp_byte(c.r);
    cur_color.g = clamp_byte(c.g);
    cur_color.b = clamp_byte(c.b);
    cur_width = (width < 0) ? 0 : width;
}

void g2d_draw_line(Point p1, Point p2) {
    if (out_file == NULL) {
        return;
    }
    int w = (cur_width > 0) ? cur_width : 1;
    fprintf(out_file,
            "  <line x1=\"%.6g\" y1=\"%.6g\" x2=\"%.6g\" y2=\"%.6g\" stroke=\"rgb(%d,%d,%d)\" stroke-width=\"%d\" />\n",
            p1.x, p1.y, p2.x, p2.y, cur_color.r, cur_color.g, cur_color.b, w);
}

void g2d_draw_rect(Point pos, Point size) {
    if (out_file == NULL) {
        return;
    }
    fprintf(out_file, "  <rect x=\"%.6g\" y=\"%.6g\" width=\"%.6g\" height=\"%.6g\" ",
            pos.x, pos.y, size.x, size.y);
    write_shape_style(out_file);
    fprintf(out_file, " />\n");
}

void g2d_draw_circle(Point center, float radius) {
    if (out_file == NULL) {
        return;
    }
    fprintf(out_file, "  <circle cx=\"%.6g\" cy=\"%.6g\" r=\"%.6g\" ",
            center.x, center.y, radius);
    write_shape_style(out_file);
    fprintf(out_file, " />\n");
}

void g2d_draw_polygon(const Point pts[], int n) {
    if (out_file == NULL || n <= 0 || n > G2D_MAX_POINTS) {
        return;
    }
    fprintf(out_file, "  <polygon points=\"");
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            fputc(' ', out_file);
        }
        fprintf(out_file, "%.6g,%.6g", pts[i].x, pts[i].y);
    }
    fprintf(out_file, "\" ");
    write_shape_style(out_file);
    fprintf(out_file, " />\n");
}

void g2d_draw_text(const char text[], Point center, float size) {
    if (out_file == NULL || text == NULL) {
        return;
    }
    fprintf(out_file,
            "  <text x=\"%.6g\" y=\"%.6g\" font-size=\"%.6g\" text-anchor=\"middle\" dominant-baseline=\"central\" fill=\"rgb(%d,%d,%d)\">",
            center.x, center.y, size, cur_color.r, cur_color.g, cur_color.b);
    write_svg_text(out_file, text);
    fprintf(out_file, "</text>\n");
}

void g2d_close_canvas(void) {
    if (out_file != NULL) {
        fprintf(out_file, "</svg>\n");
        fflush(out_file);
        if (owns_file) {
            fclose(out_file);
        }
        out_file = NULL;
        owns_file = 0;
    }
}
