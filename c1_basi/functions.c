/* Function prototypes, assert preconditions, and pass-by-copy. */
#include <assert.h>
#include <stdio.h>

const float PI = 3.14159265f;

float circle_area(float r);
void inc(int x);

int main(void) {
    printf("Area (r=2): %.2f\n", circle_area(2.0f));

    int n = 5;
    inc(n);
    printf("After inc(n): n = %d\n", n);   // still 5
    return 0;
}

float circle_area(float r) {
    assert(r > 0);
    return PI * r * r;
}

void inc(int x) {
    x++;   // modifies local copy only
}
