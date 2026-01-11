#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int* data;
    size_t size;
    size_t capacity;
} DynamicArray;

DynamicArray* create_dynamic_array(size_t initial_capacity);
void destroy_dynamic_array(DynamicArray* array);
void push_back(DynamicArray* array, int value);
int pop_back(DynamicArray* array);
int get_at(DynamicArray* array, size_t index);
void set_at(DynamicArray* array, size_t index, int value);
size_t get_size(DynamicArray* array);
size_t get_capacity(DynamicArray* array);

#endif 