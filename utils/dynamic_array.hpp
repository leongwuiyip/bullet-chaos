#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <new>
#include <cstdlib>
#include <cstdio>
#include <stdexcept>
#include <cstring> // Needed for memcpy in some compilers

// ---------------------------------------------------------
// 1. Struct Definition
// ---------------------------------------------------------
template<typename T>
struct dynamic_array {
    T* data;
    unsigned int size;
    unsigned int capacity;
};

// ---------------------------------------------------------
// 2. Function Declarations & Implementations (Together)
// ---------------------------------------------------------

/**
 * @brief Create a new dynamic array
 */
template<typename T>
dynamic_array<T>* new_dynamic_array(unsigned int capacity)
{
    dynamic_array<T>* result = (dynamic_array<T>*)malloc(sizeof(dynamic_array<T>));
    if (result == nullptr) return nullptr;

    result->data = (T*)malloc(sizeof(T)* capacity);
    result->size = 0;
    
    if(result->data == nullptr)
    {
        result->capacity = 0;
    }
    else
    {
        result->capacity = capacity;
    }

    // Call placement new constructor for each element
    for (unsigned int i = 0; i < capacity; ++i) {
        new(&result->data[i]) T();
    }

    return result;
}

/**
 * @brief Free the memory
 */
template<typename T>
void free_dynamic_array(dynamic_array<T>* array)
{
    if (array == nullptr) return;
    
    for (unsigned int i = 0; i < array->capacity; ++i) {
        array->data[i].~T();
    }

    free(array->data);
    array->data = nullptr;
    array->size = 0;
    array->capacity = 0;
    free(array);
}

/**
 * @brief Resize the capacity
 */
template<typename T>
bool resize_dynamic_array(dynamic_array<T>* array, unsigned int new_capacity)
{
    if (array == nullptr) return false;
    if (new_capacity == array->capacity) return true;

    if (new_capacity < array->size) {
        for (unsigned int i = new_capacity; i < array->size; ++i) {
            array->data[i].~T();
        }
        array->size = new_capacity;
    }

    if (new_capacity == 0) {
        std::free(array->data);
        array->data = nullptr;
        array->capacity = 0;
        return true;
    }

    T* new_data = (T*)realloc((array->data), sizeof(T) * new_capacity);
    if (!new_data) return false;

    if (new_capacity > array->capacity) {
        for (unsigned int i = array->capacity; i < new_capacity; ++i) {
            new (&new_data[i]) T();
        }
    }

    array->data = new_data;
    array->capacity = new_capacity;
    return true;
}

/**
 * @brief Append a value
 */
template<typename T>
bool add_dynamic_array(dynamic_array<T>* array, const T& value)
{
    if (array == nullptr) return false;

    if (array->capacity == 0u) {
        if (!resize_dynamic_array(array, 1u)) return false;
    } else if (array->size == array->capacity) {
        unsigned int new_cap = array->capacity * 2u;
        if (!resize_dynamic_array(array, new_cap)) return false;
    }

    array->data[array->size] = value;
    ++array->size;
    return true;
}

/**
 * @brief Get value
 */
template<typename T>
const T& get_dynamic_array(const dynamic_array<T>* array, unsigned int index)
{
    if (!array) throw std::invalid_argument("array pointer is null");
    if (index >= array->size) throw std::out_of_range("index out of range");
    return array->data[index];
}

/**
 * @brief Set value
 */
template<typename T>
void set_dynamic_array(dynamic_array<T>* array, unsigned int index, const T& value)
{
    if (!array) throw std::invalid_argument("array pointer is null");
    if (index >= array->size) throw std::out_of_range("index out of range");
    array->data[index] = value;
}

template<typename T>
void delete_dynamic_array(dynamic_array<T>* array, unsigned int index)
{
    if(!array) throw std::invalid_argument("array pointer is null");
    if(index < array->size)
    {
        for(int i = index; i < array-> size - 1; i ++)
        {
            array->data[i] = array->data[i + 1];
        }
        array->size--;
    }
}

#endif