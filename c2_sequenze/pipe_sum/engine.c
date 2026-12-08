/* Minimal C engine communicating with Python over stdin/stdout pipes.
 * Compile with: gcc -std=c11 -Wall -Wextra -pedantic engine.c -o engine
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

int main(void) {
    char line[MAX];
    while (fgets(line, MAX, stdin) != NULL) {
        int a, b;
        if (strncmp(line, "quit", 4) == 0) {
            break;
        }
        if (sscanf(line, "%d %d", &a, &b) == 2) {
            printf("%d\n", a + b);
        } else {
            printf("ERR\n");
        }
        fflush(stdout);   // required in pipes!
    }
    return 0;
}
