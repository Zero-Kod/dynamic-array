# Dynamic Array in C

A small, generic dynamic array (like a vector) written in C, with a helper for reading lines of any length.

## Features

- Stores any data type (`int`, `float`, structs, pointers)
- Grows automatically when full and shrinks when mostly empty
- Reads a full line of input with `getString`
- Single header file, standard library only

## Getting Started

Copy `dynamic_array.h` into your project and include it:

```c
#include "dynamic_array.h"
```

The header contains the function bodies, so include it in **only one** `.c` file.

## Example

```c
#include "dynamic_array.h"

int main(void)
{
    Array *nums = array_create(sizeof(int));
    if (!nums) return 1;

    for (int i = 1; i <= 5; i++)
        array_push(nums, &i);

    ARRAY_SET(nums, int, 0, 100);

    for (size_t i = 0; i < nums->size; i++)
        printf("%d ", ARRAY_GET(nums, int, i));
    printf("\n");               /* 100 2 3 4 5 */

    int last;
    if (array_pop(nums, &last))
        printf("Popped: %d\n", last);   /* Popped: 5 */

    array_free(nums);
    return 0;
}
```

Compile and run:

```bash
gcc main.c -o main
./main
```

## Storing Strings

```c
Array *names = array_create(sizeof(String));
String s;

while ((s = getString(stdin)) != NULL)
{
    if (!array_push(names, &s))
    {
        free(s);
        break;
    }
}

string_array_destroy(names);    /* frees every string and the array */
```

## API

| Function / Macro | Description | Returns |
|---|---|---|
| `array_create(elem_size)` | Creates an empty array | Pointer, or `NULL` on failure |
| `array_push(array, &elem)` | Adds an element to the end | `1` on success, `0` on failure |
| `array_pop(array, &out)` | Removes the last element into `out` | `1` on success, `0` if empty or invalid |
| `array_free(array)` | Frees the array | Nothing |
| `getString(in)` | Reads one line from a stream | String, or `NULL` at end of file or on failure |
| `string_array_destroy(array)` | Frees all strings, then the array | Nothing |
| `ARRAY_GET(array, type, i)` | Reads element `i` | The element |
| `ARRAY_SET(array, type, i, value)` | Overwrites element `i` | The value |

## Things to Keep in Mind

- `ARRAY_GET` and `ARRAY_SET` do **not** check bounds. Keep the index below `array->size`.
- A string returned by `getString` must be freed by you, unless `string_array_destroy` does it.
- Use `string_array_destroy` only on arrays of heap-allocated strings, not string literals.
