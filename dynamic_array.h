/*
See README.md for documentation and example usage.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef char* String;
typedef struct
{
    void *data;
    size_t size;
    size_t capacity;
    size_t elem_size;
} Array;

// Function Prototypes
Array *array_create(size_t elem_size);
int array_push(Array *array, const void *elem);
int array_pop(Array *array, void *out);
void array_free(Array *array);
String getString(FILE *in);
void string_array_destroy(Array *string);


#define ARRAY_GET(array, type, idx) \
    (*(type *)((char *)(array)->data + (idx) * (array)->elem_size))

#define ARRAY_SET(array, type, idx, value) \
    (*(type *)((char *)(array)->data + (idx) * (array)->elem_size) = value)


Array *array_create(size_t elem_size)
{
    if (elem_size == 0) return NULL;

    Array *array = (Array *)malloc(sizeof(Array));
    if (!array) 
        return NULL;

    array->data = malloc(elem_size);
    if (!array->data)
    {
        free(array);
        return NULL;
    }

    array->size = 0;
    array->capacity = 1;
    array->elem_size = elem_size;

    return array;
}


static int array_resize(Array *array, size_t new_capacity)
{
    void *tmp = realloc(array->data, new_capacity * array->elem_size);
    if (!tmp) return 0;

    array->data = tmp;
    array->capacity = new_capacity;

    return 1;
}


int array_push(Array *array, const void *elem)
{
    if (!array || !elem) return 0;

    if (array->size == array->capacity)
    {
        if (!array_resize(array, array->capacity * 2)) return 0;
    }

    void *dest = (char *)array->data + array->size * array->elem_size;
    memcpy(dest, elem, array->elem_size);

    array->size++;
    return 1;
}


int array_pop(Array *array, void *out)
{
    if (!array || !out || array->size == 0) return 0;

    array->size--;

    // Performing pointer arithmetic
    // Finding the memory location of source
    void *src = (char *)array->data + array->size * array->elem_size;
    memcpy(out, src, array->elem_size);

    if (array->capacity > 1 && array->size <= array->capacity / 4)
        array_resize(array, array->capacity / 2);

    return 1;
}


void array_free(Array *array)
{
    if (!array) return;

    // free internal buffer
    free(array->data);

    // free the Array struct itself
    free(array);
}


String getString(FILE *in)
{
    if (!in) return NULL;

    size_t capacity = 16;
    size_t length = 0;
    String str = (String)malloc(capacity);

    if (!str) return NULL;

    int c;
    while ((c = fgetc(in)) != EOF && c != '\n')
    {
        if (length + 1 >= capacity)
        {
            capacity *= 1.5;
            String tmp = (String)realloc(str, capacity);
            if (!tmp)
            {
                free(str);
                return NULL;
            }
            str = tmp;
        }

        str[length++] = (char)c;
    }

    if (c == EOF && length == 0)
    {
        free(str);
        return NULL;
    }

    str[length] = '\0';
    return str;
}


void string_array_destroy(Array *string)
{
    if (!string) return;

    for (int i = 0; i < string->size; i++)
    {
        char *s = ARRAY_GET(string, char *, i);
        free(s);
    }

    array_free(string);
}
