#include <stdio.h>
#include "dynamic_array.h"
void test_dynamic_array() {
    DynamicArray* array = create_dynamic_array(2);
    printf("Initial size: %zu, capacity: %zu\n", get_size(array), get_capacity(array));

    push_back(array, 10);
    push_back(array, 20);
    printf("After adding 2 elements - size: %zu, capacity: %zu\n", get_size(array), get_capacity(array));

    push_back(array, 30);
    printf("After adding 3rd element - size: %zu, capacity: %zu\n", get_size(array), get_capacity(array));

    for (size_t i = 0; i < get_size(array); i++) {
        printf("Element at index %zu: %d\n", i, get_at(array, i));
    }

    set_at(array, 1, 25);
    printf("After setting index 1 to 25: Element at index 1: %d\n", get_at(array, 1));

    int popped_value = pop_back(array);
    printf("Popped value: %d\n", popped_value);
    printf("After popping - size: %zu, capacity: %zu\n", get_size(array), get_capacity(array));

    destroy_dynamic_array(array);
}
int main() {
    test_dynamic_array();
    return 0;
}

