#include <stdlib.h>
#include "dynamic_array.h"
DynamicArray* create_dynamic_array(size_t initial_capacity) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initial_capacity * sizeof(int));
    array->size = 0;
    array->capacity = initial_capacity;
    return array;
}
void destroy_dynamic_array(DynamicArray* array) {
    free(array->data);
    free(array);
}
void push_back(DynamicArray* array, int value) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->data = (int*)realloc(array->data, array->capacity * sizeof(int));
    }
    array->data[array->size++] = value;
}
int pop_back(DynamicArray* array) {
    if (array->size == 0) {
        fprintf(stderr, "Error: Attempt to pop from empty array\n");
        exit(EXIT_FAILURE);
    }
    return array->data[--array->size];
}
int get_at(DynamicArray* array, size_t index) {
    if (index >= array->size) {
        fprintf(stderr, "Error: Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    return array->data[index];
}
void set_at(DynamicArray* array, size_t index, int value) {
    if (index >= array->size) {
        fprintf(stderr, "Error: Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    array->data[index] = value;
}
size_t get_size(DynamicArray* array) {
    return array->size;
}
size_t get_capacity(DynamicArray* array) {
    return array->capacity;
}   
