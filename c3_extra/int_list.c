/* Dynamic growable list of ints (like Python's list / C++ std::vector). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int len, cap;
} IntList;

void list_append(IntList *v, int x) {
    if (v->len == v->cap) {
        if (v->cap == 0) { v->cap = 4; }
        else { v->cap *= 2; }
        v->data = realloc(v->data, (size_t) v->cap * sizeof(int));
        assert(v->data != NULL);
    }
    v->data[v->len++] = x;
}

void list_free(IntList *v) {
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

int main(void) {
    IntList nums = {NULL, 0, 0};
    for (int i = 0; i < 10; i++) {
        list_append(&nums, i * i);
    }
    printf("len=%d, cap=%d:", nums.len, nums.cap);
    for (int i = 0; i < nums.len; i++) {
        printf(" %d", nums.data[i]);
    }
    printf("\n");
    list_free(&nums);
    return 0;
}
