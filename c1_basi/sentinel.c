/* Sum integers from stdin until EOF or non-numeric input. */
#include <stdio.h>

int main(void) {
    int v, total = 0, count = 0;
    while (scanf("%d", &v) == 1) {
        total += v;
        count++;
    }
    if (count > 0) {
        printf("Count: %d, Sum: %d, Mean: %.2f\n",
               count, total, (float) total / count);
    } else {
        printf("No values read\n");
    }
    return 0;
}
