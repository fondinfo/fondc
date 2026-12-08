/* In-place string split on a single separator character. */
#include <stdio.h>

#define MAX_PARTS 16

int split(char s[], char sep, char *parts[], int max_parts) {
    if (s[0] == '\0' || max_parts <= 0) {
        return 0;
    }
    int n = 0;
    parts[n++] = s;
    for (int i = 0; s[i] != '\0' && n < max_parts; i++) {
        if (s[i] == sep) {
            s[i] = '\0';
            parts[n++] = &s[i + 1];
        }
    }
    return n;
}

int main(void) {
    char line[] = "spam,egg,bacon,sausage";
    char *parts[MAX_PARTS];
    int n = split(line, ',', parts, MAX_PARTS);
    for (int i = 0; i < n; i++) {
        printf("%d: %s\n", i, parts[i]);
    }
    return 0;
}
