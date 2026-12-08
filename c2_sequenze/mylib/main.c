/* Compile with: gcc -std=c11 -Wall -Wextra -pedantic main.c mylib.c -o prog */
#include <stdio.h>
#include "mylib.h"

int main(void) {
    int v[] = {3, 7, 5, 6};
    printf("square(7) = %d\n", square(7));
    printf("average   = %.2f\n", average(v, 4));
    return 0;
}
