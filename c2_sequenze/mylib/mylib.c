#include <assert.h>
#include "mylib.h"

int square(int x) {
    return x * x;
}

double average(const int v[], int n) {
    assert(n > 0);
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += v[i];
    }
    return (double) total / n;
}
