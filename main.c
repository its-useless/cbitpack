/* cc main.c -o main -std=c89 -fsanitize=address -Wall -Wextra -Wpedantic -g */
#include <assert.h>
#include <stdio.h>
#include <time.h>

#define CBITPACK_IMPL 
#include "cbitpack.h"

#define true ((char)1)
#define false (!true)

void test(void) {
    BitPackedArray field = bpa_new();
    bpa_set(&field, 1, true);
    bpa_set(&field, 3, true);
    bpa_set(&field, 16, true);
    assert(bpa_get(&field, 0) == false);
    assert(bpa_get(&field, 1) == true);
    assert(bpa_get(&field, 2) == false);
    assert(bpa_get(&field, 3) == true);
    assert(bpa_get(&field, 8) == false);
    assert(bpa_get(&field, 16) == true);
    bpa_free(&field);
}

BitPackedArray get_random_field(size_t n) {
    size_t i;
    BitPackedArray field = bpa_new();

    for (i = 0; i < n; i++) {
        bpa_set(&field, i, rand() & 1);
    }

    return field;
}

void print_field(BitPackedArray* field, size_t cols) {
    size_t i;
    size_t size;
    size = bpa_bits_size(field);
    for (i = 0; i < size; i++) {
        printf("%d ", bpa_get(field, i));
        if ((i + 1) % cols == 0) {
            puts("");
        }
    }
}

int main(void) {
    test();
    {
        size_t i;
        srand(time(NULL));

        for (i = 0; i < 3; i++) {
            BitPackedArray field = get_random_field(256);
            print_field(&field, 32);

            printf("size (bits): %lu\n", bpa_bits_size(&field));
            printf("size: %lu\n", field.size);
            bpa_free(&field);
        }
    }
    return 0;
}
