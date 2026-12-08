/* Roll a 6-sided die 5 times. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));   // once, at the start

    for (int i = 0; i < 5; i++) {
        printf("%d\n", rand() % 6 + 1);   // 1..6
    }
    return 0;
}
