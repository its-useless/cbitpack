#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BitPackedArray {
    char* data;
    size_t size;
} BitPackedArray;

BitPackedArray bpa_new(void);
void bpa_free(BitPackedArray* field);
void bpa_set(BitPackedArray* field, size_t index, char v);
char bpa_get(BitPackedArray* field, size_t index);
size_t bpa_bits_size(BitPackedArray* field);

#ifdef CBITPACK_IMPL
    #include <stdlib.h>

BitPackedArray bpa_new(void) {
    BitPackedArray field;
    field.data = NULL;
    field.size = 0;
    return field;
}

void bpa_free(BitPackedArray* field) {
    if (field->data)
        free(field->data);
    field->data = NULL;
    field->size = 0;
}

void __bpa_resize_to_fit(BitPackedArray* field, size_t i) {
    size_t j;
    size_t size = (i / 8) + 1;
    if (size > field->size || field->data == NULL) {
        char* data = (char*)realloc(field->data, size);
        if (!data)
            return;
        field->data = data;
        for (j = field->size; j < size; j++) {
            field->data[j] = 0;
        }
        field->size = size;
    }
}

void bpa_set(BitPackedArray* field, size_t index, char v) {
    size_t i, off;
    char* byte;

    __bpa_resize_to_fit(field, index);

    i = index / 8;
    off = index % 8;
    byte = &field->data[i];

    if (v)
        *byte |= (1 << off);
    else
        *byte &= ~(1 << off);
}

char bpa_get(BitPackedArray* field, size_t index) {
    size_t i, off;
    char* byte;

    __bpa_resize_to_fit(field, index);

    i = index / 8;
    off = index % 8;
    byte = &field->data[i];

    return (*byte >> off) & 1;
}

size_t bpa_bits_size(BitPackedArray* field) {
    return field->size * 8;
}
#endif

#ifdef __cplusplus
}
#endif
