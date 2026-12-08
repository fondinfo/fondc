/* Pointers: swap, output parameters (min_max), and pointer to struct (->). */
#include <assert.h>
#include <stdio.h>

typedef struct {
    float x, y;
} Point;

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void min_max(const int v[], int n, int *min, int *max) {
    assert(n > 0);
    *min = *max = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] < *min) { *min = v[i]; }
        if (v[i] > *max) { *max = v[i]; }
    }
}

void translate(Point *p, float dx, float dy) {
    p->x += dx;   // same as (*p).x += dx
    p->y += dy;
}

int main(void) {
    int x = 3, y = 9;
    swap(&x, &y);
    printf("After swap: x=%d, y=%d\n", x, y);

    int w[] = {3, 7, 5, 6, 2};
    int lo, hi;
    min_max(w, 5, &lo, &hi);
    printf("min=%d, max=%d\n", lo, hi);

    Point pos = {10.0f, 20.0f};
    translate(&pos, 5.0f, -3.0f);
    printf("pos=(%.1f, %.1f)\n", pos.x, pos.y);
    return 0;
}
