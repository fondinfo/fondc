/* Read a line with read_line and count ASCII digits and vowels. */
#include <stdio.h>
#include <string.h>

#define MAX 100

int read_line(char s[], int cap) {
    if (fgets(s, cap, stdin) == NULL) {
        return -1;
    }
    int len = strcspn(s, "\r\n");   // find first '\r' or '\n'
    s[len] = '\0';
    return len;
}

int main(void) {
    char line[MAX];
    printf("Text? ");
    int len = read_line(line, MAX);
    if (len < 0) {
        return 0;
    }

    int digits = 0, vowels = 0;
    for (int i = 0; i < len; i++) {
        char c = line[i];
        if ('A' <= c && c <= 'Z') {
            c += 'a' - 'A';   // +32 in ASCII
        }
        if ('0' <= c && c <= '9') {
            digits++;
        } else if (c == 'a' || c == 'e' || c == 'i' ||
                   c == 'o' || c == 'u') {
            vowels++;
        }
    }
    printf("Length: %d, Digits: %d, Vowels: %d\n", len, digits, vowels);
    return 0;
}
