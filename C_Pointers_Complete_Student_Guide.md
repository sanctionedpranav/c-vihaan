# C Pointers – Complete Practical Student Guide

A practical guide to understanding memory addresses, pointers, arrays, strings, functions, structures, and dynamic memory in C.

---

## Learning roadmap

By the end of this guide, you should be able to:

1. Explain how variables are stored in memory and what an address represents.
2. Declare pointers, store addresses, and access values through pointers.
3. Use the address-of (`&`) and dereference (`*`) operators correctly.
4. Perform valid pointer arithmetic and understand its relationship with arrays.
5. Pass values and addresses to functions and modify caller variables.
6. Work with arrays, strings, pointer-to-pointer variables, and structures.
7. Allocate and release memory using `malloc()`, `calloc()`, `realloc()`, and `free()`.
8. Identify common pointer errors such as wild pointers, dangling pointers, memory leaks, and out-of-bounds access.
9. Solve practical pointer-based programming and DSA problems.

> **Important:** A pointer is not the value stored at an address. A pointer is a variable whose value is an address. Dereferencing the pointer accesses the object at that address, provided the pointer is valid.

---

# 1. Why do pointers exist?

Consider a program that stores a student's age:

```c
int age = 21;
```

The variable `age` stores the integer value `21`. The program also stores that variable somewhere in memory. The memory location has an address.

Pointers allow a program to store and work with that address.

Pointers are useful when we need to:

- Modify a variable inside a function.
- Traverse arrays efficiently.
- Work with strings and character buffers.
- Allocate memory while the program is running.
- Build linked lists, trees, graphs, stacks, and queues.
- Work with structures and low-level system interfaces.
- Pass large objects to functions without copying the entire object.

## 1.1 A simple memory picture

Suppose this declaration is executed:

```c
int age = 21;
```

A simplified memory representation could look like this:

```text
             A simplified view of memory

       Variable                         Memory
    +-------------+              +------------------+
    | name: age   |              |                  |
    | value: 21   |              |       21         |
    +-------------+              +------------------+
                                       Address
                                      0x1000
```

The address `0x1000` is only an illustrative example. A real address is assigned by the running program and will normally be different.

We can print the address using `%p`:

```c
#include <stdio.h>

int main(void)
{
    int age = 21;

    printf("Value of age: %d\n", age);
    printf("Address of age: %p\n", (void *)&age);

    return 0;
}
```

Possible output (your address will differ):

```text
Value of age: 21
Address of age: 0x7ff... 
```

Use `%p` to print an object pointer. Converting the pointer to `void *` for this call is the portable format expected by `%p`.

---

# 2. Understanding the pointer syntax

A pointer is declared using `*` with a type.

```c
int *ptr;
```

This means `ptr` is a pointer to an `int`.

Other examples:

```c
char *charPtr;       // Pointer to char
float *floatPtr;     // Pointer to float
double *doublePtr;   // Pointer to double
```

The pointer's type tells the compiler what kind of object is expected at the address and how operations such as dereferencing and pointer arithmetic should work.

## 2.1 Three important operators and expressions

| Expression | Meaning |
|---|---|
| `&age` | Address of `age` |
| `ptr = &age` | Store the address of `age` in `ptr` |
| `*ptr` | Access the object pointed to by `ptr` |

Example:

```c
#include <stdio.h>

int main(void)
{
    int age = 21;
    int *ptr = &age;

    printf("age = %d\n", age);
    printf("address of age = %p\n", (void *)&age);
    printf("ptr stores = %p\n", (void *)ptr);
    printf("value through ptr = %d\n", *ptr);

    return 0;
}
```

The following relationship is true:

```c
ptr == &age
*ptr == age
```

The first compares addresses. The second compares values.

## 2.2 Visualizing a pointer

```c
int age = 21;
int *ptr = &age;
```

Conceptual diagram:

```text
       ptr variable                         age variable
    +------------------+                 +------------------+
    | stores address   |                 | stores value     |
    |     0x1000       | ---------------->|       21         |
    +------------------+                 +------------------+
          ptr                                  age

       *ptr means: access the integer stored at the address in ptr
```

Do not memorize the sample address. Understand the relationship: `ptr` stores the address of `age`, and `*ptr` accesses `age`.

---

# 3. The address-of (`&`) operator

The address-of operator gives the address of an object.

```c
#include <stdio.h>

int main(void)
{
    int number = 100;
    char grade = 'A';
    float price = 49.5f;

    printf("number address: %p\n", (void *)&number);
    printf("grade address:  %p\n", (void *)&grade);
    printf("price address:  %p\n", (void *)&price);

    return 0;
}
```

The three variables have their own storage locations. Their addresses may not be consecutive because the compiler and implementation decide how objects are arranged and aligned.

## 3.1 Why do we write `&` with `scanf()`?

Consider:

```c
int age;
scanf("%d", &age);
```

`scanf()` needs the location where it should store the input. Therefore, we pass the address of `age`.

For a character array used with `%s`, the array expression already converts to a pointer to its first element:

```c
char name[30];
scanf("%29s", name);
```

Do not write `&name` for this ordinary `%s` use. Also remember that `%s` stops at whitespace; use `fgets()` when a full line is needed.

---

# 4. The dereference (`*`) operator

The dereference operator accesses the object at the address stored in a pointer.

```c
int number = 100;
int *ptr = &number;

printf("%d", *ptr);  // 100
```

We can also modify the original variable through the pointer:

```c
#include <stdio.h>

int main(void)
{
    int number = 100;
    int *ptr = &number;

    *ptr = 500;

    printf("number = %d\n", number);
    printf("*ptr = %d\n", *ptr);

    return 0;
}
```

Output:

```text
number = 500
*ptr = 500
```

Why did `number` change? Because `ptr` points to `number`. Assigning `500` to `*ptr` writes to the same object as assigning `500` to `number`.

## 4.1 `*` has two common uses

The same symbol appears in declarations and expressions:

```c
int *ptr;       // Declaration: ptr is a pointer to int
int value = 10;
ptr = &value;
printf("%d", *ptr);  // Expression: dereference ptr
```

The meaning depends on context.

## 4.2 A pointer must be valid before dereferencing

This is unsafe:

```c
int *ptr;
*ptr = 10;  // WRONG: ptr was never initialized
```

`ptr` contains an indeterminate value. It does not safely point to an object that the program may modify.

Correct:

```c
int value = 0;
int *ptr = &value;

*ptr = 10;
```

---

# 5. Updating a value using a pointer

This small program brings together declaration, address storage, dereferencing, and modification.

```c
#include <stdio.h>

int main(void)
{
    int marks = 75;
    int *ptr = &marks;

    printf("Before: %d\n", marks);

    *ptr = 95;

    printf("After: %d\n", marks);

    return 0;
}
```

Output:

```text
Before: 75
After: 95
```

### Practice

Change the program so that:

1. `marks` starts at `50`.
2. The pointer increases the marks by `10`.
3. The pointer doubles the updated marks.
4. Both the original variable and `*ptr` are printed after each operation.

Try to predict the output before running the program.

---

# 6. NULL pointers

A null pointer is a pointer value that is guaranteed not to point to an object or function. Use `NULL` to represent that no valid target is currently assigned.

```c
int *ptr = NULL;
```

Check before using it:

```c
#include <stdio.h>

int main(void)
{
    int *ptr = NULL;

    if (ptr == NULL)
    {
        printf("Pointer is not pointing to an object\n");
    }

    return 0;
}
```

Do not dereference a null pointer:

```c
int *ptr = NULL;
*ptr = 10;  // WRONG: undefined behavior
```

A null pointer is useful for initialization, indicating the absence of a resource, and checking whether a function returned a valid pointer.

---

# 7. Pointer arithmetic

Pointer arithmetic lets us move between elements of an array. It is not ordinary byte-by-byte arithmetic: the movement is scaled according to the pointed-to type.

Consider:

```c
int arr[] = {10, 20, 30, 40};
int *ptr = arr;
```

`ptr` points to `arr[0]`.

```text
Array elements (illustrative addresses)

   arr[0]       arr[1]       arr[2]       arr[3]
  +--------+   +--------+   +--------+   +--------+
  |   10   |   |   20   |   |   30   |   |   40   |
  +--------+   +--------+   +--------+   +--------+
  0x1000       0x1004       0x1008       0x100C
      ^
      |
     ptr
```

The addresses shown assume an `int` occupies four bytes. This is common, but C does not require every implementation to use four-byte `int` values.

Example:

```c
#include <stdio.h>

int main(void)
{
    int arr[] = {10, 20, 30, 40};
    int *ptr = arr;

    printf("*ptr = %d\n", *ptr);

    ptr++;
    printf("After ptr++: %d\n", *ptr);

    ptr++;
    printf("After another ptr++: %d\n", *ptr);

    ptr--;
    printf("After ptr--: %d\n", *ptr);

    return 0;
}
```

Output:

```text
*ptr = 10
After ptr++: 20
After another ptr++: 30
After ptr--: 20
```

## 7.1 What does `ptr++` actually do?

If `ptr` is an `int *`, `ptr++` advances it to the next `int` element. It does not necessarily add one byte.

For a pointer to `char`, the next element is one byte away because `sizeof(char)` is defined as 1.

| Operation | Meaning |
|---|---|
| `ptr++` | Move to next element |
| `ptr--` | Move to previous element |
| `ptr + 2` | Move two elements forward |
| `ptr - 1` | Move one element backward |
| `*ptr` | Access current element |
| `*(ptr + 2)` | Access element two positions ahead |

## 7.2 Valid pointer arithmetic rules

Pointer arithmetic is defined within an array object and may produce a pointer one position past the final element. A one-past pointer may be used for comparison or as an end marker, but it must not be dereferenced.

For an array of four elements:

```c
int arr[] = {10, 20, 30, 40};
int *ptr = arr;

ptr = ptr + 3;  // Valid: points to arr[3]
ptr = ptr + 1;  // Valid: one past the final element
// printf("%d", *ptr);  // WRONG: do not dereference one-past pointer
```

Do not move a pointer outside the array and then dereference it. Pointer arithmetic on unrelated objects is not a way to navigate memory safely.

## 7.3 Pointer subtraction

Subtracting two pointers into the same array gives the number of elements between them.

```c
#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int arr[] = {10, 20, 30, 40, 50};

    int *start = &arr[0];
    int *end = &arr[4];

    ptrdiff_t distance = end - start;

    printf("Element distance = %td\n", distance);

    return 0;
}
```

Output:

```text
Element distance = 4
```

The result type is `ptrdiff_t`, declared in `<stddef.h>`.

---

# 8. Relationship between arrays and pointers

Arrays and pointers are closely related, but they are not the same thing.

```c
int arr[] = {10, 20, 30, 40};
int *ptr = arr;
```

In most expressions, an array expression is converted (often called *decays*) to a pointer to its first element.

Therefore:

```c
arr       // Usually converts to &arr[0]
&arr[0]   // Address of first element
ptr       // Stores the address of arr[0]
```

These expressions access the same element:

```c
arr[0]
*arr
*ptr
ptr[0]
```

These expressions also access the second element:

```c
arr[1]
*(arr + 1)
*(ptr + 1)
ptr[1]
```

## 8.1 Array indexing is pointer arithmetic

The C language defines array subscripting so that:

```c
arr[i]
```

is equivalent to:

```c
*(arr + i)
```

Example:

```c
#include <stdio.h>

int main(void)
{
    int arr[] = {5, 10, 15, 20};

    for (int i = 0; i < 4; i++)
    {
        printf("arr[%d] = %d, *(arr + %d) = %d\n",
               i, arr[i], i, *(arr + i));
    }

    return 0;
}
```

## 8.2 Arrays are not pointers

This distinction matters:

```c
int arr[5] = {1, 2, 3, 4, 5};
int *ptr = arr;

printf("%zu\n", sizeof(arr));
printf("%zu\n", sizeof(ptr));
```

- `sizeof(arr)` gives the total size of the whole array in bytes.
- `sizeof(ptr)` gives the size of the pointer variable.

The pointer size is implementation-dependent. It is not necessarily the same as the array size.

Also, an array name cannot be reassigned:

```c
int arr1[] = {1, 2, 3};
int arr2[] = {4, 5, 6};

// arr1 = arr2;  // Invalid: arrays cannot be assigned this way
```

A pointer variable can be reassigned:

```c
int *ptr = arr1;
ptr = arr2;  // Valid: ptr now points to arr2[0]
```

## 8.3 `arr`, `&arr[0]`, and `&arr`

These expressions are related but have different types:

```c
int arr[5] = {10, 20, 30, 40, 50};

arr       // In most expressions: int * (points to arr[0])
&arr[0]   // int * (address of first element)
&arr      // int (*)[5] (pointer to the entire array)
```

A pointer to an array is declared using parentheses:

```c
int (*arrayPtr)[5] = &arr;
```

Do not confuse this with:

```c
int *elementPtr = arr;
```

`elementPtr` points to the first integer. `arrayPtr` points to the entire five-element array.

---

# 9. Traversing an array using pointers

The usual array traversal:

```c
for (int i = 0; i < n; i++)
{
    printf("%d ", arr[i]);
}
```

Can also be written using a pointer:

```c
#include <stdio.h>

int main(void)
{
    int arr[] = {10, 20, 30, 40, 50};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    int *ptr = arr;

    for (int i = 0; i < n; i++)
    {
        printf("%d ", *(ptr + i));
    }

    return 0;
}
```

Another version moves the pointer itself:

```c
int *ptr = arr;
int *end = arr + n;

while (ptr < end)
{
    printf("%d ", *ptr);
    ptr++;
}
```

`end` points one past the last element. The loop compares pointers within the same array and dereferences only valid elements.

---

# 10. Pointers and functions

Pointers are especially useful when a function needs to change a variable owned by its caller.

## 10.1 Understanding pass by value

C passes function arguments by value. That means the function receives its own copy of the argument.

```c
#include <stdio.h>

void changeValue(int x)
{
    x = 100;
}

int main(void)
{
    int number = 10;

    changeValue(number);

    printf("number = %d\n", number);

    return 0;
}
```

Output:

```text
number = 10
```

The function changed its local parameter, not the caller's variable.

## 10.2 Modify a caller's variable using a pointer

```c
#include <stdio.h>

void changeValue(int *x)
{
    *x = 100;
}

int main(void)
{
    int number = 10;

    changeValue(&number);

    printf("number = %d\n", number);

    return 0;
}
```

Output:

```text
number = 100
```

What happened?

1. `&number` passes the address of `number`.
2. The parameter `x` receives a copy of that address.
3. `*x = 100` modifies the object at that address.
4. That object is the original `number` in `main()`.

Diagram:

```text
main()                              changeValue()
+------------------+               +------------------+
| number = 10      |<--------------| x stores address  |
| address: 0x1000  |               | 0x1000            |
+------------------+               +------------------+
                                          |
                                          | *x = 100
                                          v
                                  Updates main's number
```

## 10.3 Swap two numbers using pointers

A classic pointer problem:

```c
#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void)
{
    int x = 10;
    int y = 20;

    printf("Before swap: x = %d, y = %d\n", x, y);

    swap(&x, &y);

    printf("After swap:  x = %d, y = %d\n", x, y);

    return 0;
}
```

Output:

```text
Before swap: x = 10, y = 20
After swap:  x = 20, y = 10
```

### Dry run

| Statement | `x` | `y` | `temp` |
|---|---:|---:|---:|
| Initial | 10 | 20 | — |
| `temp = *a` | 10 | 20 | 10 |
| `*a = *b` | 20 | 20 | 10 |
| `*b = temp` | 20 | 10 | 10 |

## 10.4 Return multiple results using pointer parameters

A C function directly returns one value. Pointer parameters can be used to write multiple results into caller-provided variables.

```c
#include <stdio.h>

void findMinMax(const int arr[], int n, int *minimum, int *maximum)
{
    if (n <= 0)
    {
        return;
    }

    *minimum = arr[0];
    *maximum = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] < *minimum)
        {
            *minimum = arr[i];
        }

        if (arr[i] > *maximum)
        {
            *maximum = arr[i];
        }
    }
}

int main(void)
{
    int arr[] = {12, 5, 30, 8, 21};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    int minValue;
    int maxValue;

    findMinMax(arr, n, &minValue, &maxValue);

    printf("Minimum = %d\n", minValue);
    printf("Maximum = %d\n", maxValue);

    return 0;
}
```

`const int arr[]` means this function will not modify the elements through this parameter. The `minimum` and `maximum` pointers are output parameters.

The caller must pass valid addresses for those output parameters.

---

# 11. Pointers and strings

A C string is a sequence of characters ending with `\0`. A `char *` can point to the first character of a string.

```c
char str[] = "Hello";
char *ptr = str;
```

Diagram:

```text
str array:
+-----+-----+-----+-----+-----+------+
| 'H' | 'e' | 'l' | 'l' | 'o' | '\0' |
+-----+-----+-----+-----+-----+------+
   ^
   |
  ptr
```

Example: print every character using a pointer.

```c
#include <stdio.h>

int main(void)
{
    char str[] = "Hello";
    char *ptr = str;

    while (*ptr != '\0')
    {
        printf("%c\n", *ptr);
        ptr++;
    }

    return 0;
}
```

## 11.1 Modify a string using a pointer

```c
#include <stdio.h>

int main(void)
{
    char str[] = "hello";
    char *ptr = str;

    while (*ptr != '\0')
    {
        if (*ptr >= 'a' && *ptr <= 'z')
        {
            *ptr = (char)(*ptr - 'a' + 'A');
        }

        ptr++;
    }

    printf("%s\n", str);

    return 0;
}
```

Output:

```text
HELLO
```

The array is modifiable, so changing its elements through the pointer is valid.

## 11.2 Array of characters vs pointer to a string literal

```c
char first[] = "Hello";
const char *second = "World";
```

- `first` is a modifiable array containing a copy of the characters and the null terminator.
- `second` points to a string literal. It is declared `const` because modifying a string literal has undefined behavior.

This is unsafe:

```c
char *message = "Hello";
message[0] = 'Y';  // Undefined behavior
```

Prefer:

```c
char message[] = "Hello";
message[0] = 'Y';
```

---

# 12. Pointer to pointer (double pointer)

A pointer stores the address of an object. A pointer-to-pointer stores the address of a pointer variable.

```c
int number = 50;
int *ptr = &number;
int **doublePtr = &ptr;
```

Diagram:

```text
 doublePtr                     ptr                     number
+-------------+             +-------------+          +-------------+
| address of  |             | address of  |          | value       |
| ptr         |------------>| number      |--------->| 50          |
+-------------+             +-------------+          +-------------+
       |                          |                        |
       |                          |                        |
    **doublePtr                 *ptr                    number
    gives 50                    gives 50                  gives 50
```

Example:

```c
#include <stdio.h>

int main(void)
{
    int number = 50;
    int *ptr = &number;
    int **doublePtr = &ptr;

    printf("number = %d\n", number);
    printf("*ptr = %d\n", *ptr);
    printf("**doublePtr = %d\n", **doublePtr);

    **doublePtr = 100;

    printf("After update: number = %d\n", number);

    return 0;
}
```

Output:

```text
number = 50
*ptr = 50
**doublePtr = 50
After update: number = 100
```

## 12.1 Why do we need a double pointer?

One common use is allowing a function to change the caller's pointer itself, not just the object that the pointer points to.

```c
#include <stdio.h>

void pointToSecond(int **ptr, int *target)
{
    *ptr = target;
}

int main(void)
{
    int first = 10;
    int second = 20;

    int *ptr = &first;

    printf("Before: %d\n", *ptr);

    pointToSecond(&ptr, &second);

    printf("After: %d\n", *ptr);

    return 0;
}
```

Output:

```text
Before: 10
After: 20
```

Why pass `&ptr`? Because the function needs the address of the pointer variable so it can update that pointer variable.

## 12.2 Practical use: allocate memory inside a function

```c
#include <stdio.h>
#include <stdlib.h>

int createInteger(int **out)
{
    *out = malloc(sizeof **out);

    if (*out == NULL)
    {
        return 0;
    }

    **out = 42;
    return 1;
}

int main(void)
{
    int *number = NULL;

    if (!createInteger(&number))
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Value = %d\n", *number);

    free(number);
    number = NULL;

    return 0;
}
```

The function writes the newly allocated address into the caller's pointer variable.

---

# 13. Pointers and two-dimensional arrays

Consider a matrix:

```c
int matrix[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};
```

The elements are stored in row-major order in contiguous storage:

```text
matrix

             Column 0   Column 1   Column 2
            +----------+----------+----------+
Row 0       |    1     |    2     |    3     |
            +----------+----------+----------+
Row 1       |    4     |    5     |    6     |
            +----------+----------+----------+

Contiguous element order: 1, 2, 3, 4, 5, 6
```

A pointer to a row of three integers can be declared as:

```c
int (*ptr)[3] = matrix;
```

Here, `ptr` points to an array of three `int` values.

Example:

```c
#include <stdio.h>

int main(void)
{
    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    int (*ptr)[3] = matrix;

    printf("%d\n", ptr[0][0]);  // 1
    printf("%d\n", ptr[0][2]);  // 3
    printf("%d\n", ptr[1][1]);  // 5

    printf("Using pointer arithmetic: %d\n", *(*(ptr + 1) + 2));

    return 0;
}
```

Output:

```text
1
3
5
Using pointer arithmetic: 6
```

The expression:

```c
*(*(ptr + 1) + 2)
```

means:

1. `ptr + 1`: move to row 1.
2. `*(ptr + 1)`: access row 1.
3. `*(ptr + 1) + 2`: move to column 2 in that row.
4. The outer `*` reads the value at that location.

## 13.1 Passing a 2D array to a function

For a fixed number of columns, the function parameter can be written as:

```c
void printMatrix(int rows, int matrix[][3])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}
```

The column dimension is needed so the compiler can calculate the location of each row. For variable dimensions, use a pointer-to-VLA parameter:

```c
void printMatrix(int rows, int cols, int matrix[rows][cols])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}
```

Variable-length arrays are supported by many C implementations, but their support is optional in C11 and later. Check the compiler and language mode being used.

---

# 14. `void *` – Generic object pointer

A `void *` is a generic object pointer. It can hold the address of an object of any data type. Before accessing the object, convert it to a pointer to the correct type.

```c
#include <stdio.h>

int main(void)
{
    int number = 10;
    float price = 25.5f;

    void *ptr;

    ptr = &number;
    printf("Integer = %d\n", *(int *)ptr);

    ptr = &price;
    printf("Float = %.2f\n", *(float *)ptr);

    return 0;
}
```

Output:

```text
Integer = 10
Float = 25.50
```

In C, an object pointer can be converted to `void *` and back to its original object pointer type. A `void *` cannot be dereferenced directly because it has no pointed-to object type for the compiler to use.

Do not confuse `void *` with a function pointer. They are not interchangeable in portable ISO C.

---

# 15. `const` with pointers

`const` can apply to the value being pointed to, the pointer itself, or both.

## 15.1 Pointer to constant data

```c
const int *ptr;
```

or:

```c
int const *ptr;
```

The pointer may be changed to point elsewhere, but the object cannot be modified through this pointer.

```c
int a = 10;
int b = 20;

const int *ptr = &a;

// *ptr = 50;  // Not allowed through ptr
ptr = &b;      // Allowed
```

## 15.2 Constant pointer

```c
int *const ptr = &a;
```

The pointer must keep the same address, but the object can be modified through it.

```c
int a = 10;
int b = 20;

int *const ptr = &a;

*ptr = 50;     // Allowed
// ptr = &b;   // Not allowed
```

## 15.3 Constant pointer to constant data

```c
const int *const ptr = &a;
```

Neither the pointer nor the object may be changed through this pointer.

### Quick comparison

| Declaration | Change where pointer points? | Modify value through pointer? |
|---|---:|---:|
| `int *ptr` | Yes | Yes |
| `const int *ptr` | Yes | No |
| `int *const ptr` | No | Yes |
| `const int *const ptr` | No | No |

`const` restricts what can be done through that particular expression. It does not necessarily make the original object immutable through every other possible access path.

---

# 16. Pointers to structures

A pointer can store the address of a structure variable.

```c
#include <stdio.h>

struct Student
{
    int roll;
    float marks;
};

int main(void)
{
    struct Student s = {101, 92.5f};
    struct Student *ptr = &s;

    printf("Roll = %d\n", (*ptr).roll);
    printf("Marks = %.2f\n", (*ptr).marks);

    printf("Using arrow operator: %d\n", ptr->roll);

    return 0;
}
```

Output:

```text
Roll = 101
Marks = 92.50
Using arrow operator: 101
```

The arrow operator `->` is shorthand for dereference followed by member access:

```c
ptr->roll
```

is equivalent to:

```c
(*ptr).roll
```

Parentheses are required in the second expression because the member access operator `.` has higher precedence than unary `*`.

## 16.1 Linked list connection

A linked list node commonly contains:

1. Data.
2. A pointer to the next node.

```c
struct Node
{
    int data;
    struct Node *next;
};
```

Diagram:

```text
 head
  |
  v
+---------+---------+     +---------+---------+     +---------+---------+
| data: 10|  next --|---->| data: 20|  next --|---->| data: 30|  NULL   |
+---------+---------+     +---------+---------+     +---------+---------+
```

The `next` pointer stores the address of the next node. The last node uses a null pointer to indicate that there is no next node.

---

# 17. Memory areas and pointer lifetime

To use pointers safely, understand that objects have storage duration and lifetime. A common introductory model describes a program's memory using areas such as code, static/global storage, stack, and heap.

```text
A simplified process memory picture

+----------------------------------+
| Program code                     |
+----------------------------------+
| Static/global storage            |
| Global and static objects        |
+----------------------------------+
| Heap                             |
| Dynamically allocated objects    |
|                                  |
|          (may grow upward)        |
|                                  |
+----------------------------------+
| Stack                            |
| Typical function call storage    |
|          (may grow downward)      |
+----------------------------------+
```

This is a teaching model, not a layout guaranteed by the C language. Real implementations may organize memory differently.

## 17.1 Local variables

```c
void example(void)
{
    int number = 10;
}
```

`number` is an automatic local object. Its lifetime ends when execution leaves its block.

## 17.2 Global and static variables

Objects with static storage duration exist for the entire execution of the program.

```c
int globalCount = 0;

void update(void)
{
    static int calls = 0;
    calls++;
}
```

## 17.3 Dynamically allocated memory

Memory obtained using `malloc()`, `calloc()`, or `realloc()` remains allocated until it is released with `free()` or the program terminates.

The pointer variable used to store the address may itself be local, but the allocated object has a separate lifetime.

---

# 18. Dynamic memory allocation

So far, arrays have usually had a size known when they were declared. But what happens when the program needs to decide the amount of memory while it is running?

For example:

- A user enters how many students are in a class.
- A program loads a file whose size is not known in advance.
- A data structure grows as new elements are added.

Dynamic memory allocation provides a way to request storage during program execution.

Include:

```c
#include <stdlib.h>
```

The main functions are:

| Function | Purpose |
|---|---|
| `malloc()` | Allocate a block of memory; contents are uninitialized |
| `calloc()` | Allocate space for an array and initialize all bytes to zero |
| `realloc()` | Resize an existing allocated block |
| `free()` | Release an allocated block |

## 18.1 `malloc()`

`malloc()` requests a block of memory of a specified number of bytes. It returns a pointer to the allocated storage, or `NULL` if the allocation fails.

Syntax:

```c
pointer = malloc(number_of_bytes);
```

Example: allocate space for five integers.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 5;

    int *arr = malloc((size_t)n * sizeof *arr);

    if (arr == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        arr[i] = (i + 1) * 10;
    }

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}
```

Output:

```text
10 20 30 40 50
```

### Why use `sizeof *arr`?

```c
malloc((size_t)n * sizeof *arr)
```

`sizeof *arr` is the size of the object that `arr` points to. This keeps the allocation correct even if the pointer type changes later.

In C, do not cast the return value of `malloc()` unnecessarily. `void *` converts implicitly to an object pointer type in C.

### Memory diagram

```text
Local pointer variable                 Dynamically allocated block
+----------------------+              +------+------+------+------+------+
| arr stores an address|------------->|  10  |  20  |  30  |  40  |  50  |
+----------------------+              +------+------+------+------+------+
                                                5 integer elements
```

The pointer variable `arr` and the allocated block are different objects.

## 18.2 `calloc()`

`calloc()` allocates space for a number of elements and initializes all allocated bytes to zero.

Syntax:

```c
pointer = calloc(number_of_elements, size_of_each_element);
```

Example:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 5;

    int *arr = calloc((size_t)n, sizeof *arr);

    if (arr == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}
```

For ordinary integer objects, the all-bits-zero representation corresponds to integer zero on standard conforming implementations. More generally, `calloc()` guarantees zeroed bytes; it is not a universal substitute for assigning semantic initial values to every possible type.

## 18.3 `malloc()` vs `calloc()`

| `malloc()` | `calloc()` |
|---|---|
| Takes total byte count | Takes element count and element size |
| Allocated bytes are uninitialized | Allocated bytes are all zero |
| Often used for one block or an array | Convenient for zeroed arrays |

Example:

```c
int *a = malloc(5 * sizeof *a);
int *b = calloc(5, sizeof *b);
```

Do not read values from `a` until you have assigned them. `malloc()` does not initialize the allocated contents.

## 18.4 `realloc()`

`realloc()` changes the size of an existing allocated block. It may move the block to a different memory location.

Example: resize an array from three integers to five.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *arr = malloc(3 * sizeof *arr);

    if (arr == NULL)
    {
        return 1;
    }

    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;

    int *temp = realloc(arr, 5 * sizeof *arr);

    if (temp == NULL)
    {
        // The original arr is still allocated and remains valid.
        free(arr);
        return 1;
    }

    arr = temp;

    arr[3] = 40;
    arr[4] = 50;

    for (int i = 0; i < 5; i++)
    {
        printf("%d ", arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}
```

Output:

```text
10 20 30 40 50
```

### Why use a temporary pointer?

Avoid this pattern:

```c
arr = realloc(arr, newSize);  // Risky pattern
```

If `realloc()` fails, it returns `NULL` while the original allocated block is still allocated. Assigning directly to `arr` loses the only pointer to that block, causing a memory leak.

Use:

```c
int *temp = realloc(arr, newSize);

if (temp != NULL)
{
    arr = temp;
}
```

The example above handles failure by releasing the original allocation and exiting. Another valid strategy is to keep using the original block and continue without resizing.

Avoid using `realloc(ptr, 0)` as a portable way to free memory; behavior has changed across C standards and implementations. Use `free(ptr)` explicitly.

## 18.5 `free()`

Every successfully allocated block should eventually be released when it is no longer needed.

```c
int *ptr = malloc(5 * sizeof *ptr);

if (ptr == NULL)
{
    return 1;
}

/* Use ptr */

free(ptr);
ptr = NULL;
```

`free()` releases the allocated block. It does not automatically set the pointer variable to `NULL`, so assigning `NULL` afterward can prevent accidental reuse of that same pointer variable.

Only pass a pointer returned by a memory allocation function (and not already freed) to `free()`, or pass `NULL`. Do not free ordinary local arrays or global variables.

---

# 19. Dynamic array – practical program

A program that asks the user how many marks must be stored, allocates the required memory, reads the marks, and calculates the average.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    printf("How many students? ");

    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Please enter a positive number.\n");
        return 1;
    }

    int *marks = malloc((size_t)n * sizeof *marks);

    if (marks == NULL)
    {
        printf("Unable to allocate memory.\n");
        return 1;
    }

    int total = 0;

    for (int i = 0; i < n; i++)
    {
        printf("Enter marks for student %d: ", i + 1);

        if (scanf("%d", &marks[i]) != 1)
        {
            printf("Invalid input.\n");
            free(marks);
            return 1;
        }

        total += marks[i];
    }

    double average = (double)total / n;

    printf("Total marks = %d\n", total);
    printf("Average marks = %.2f\n", average);

    free(marks);
    marks = NULL;

    return 0;
}
```

Example run:

```text
How many students? 3
Enter marks for student 1: 80
Enter marks for student 2: 90
Enter marks for student 3: 70
Total marks = 240
Average marks = 80.00
```

This example demonstrates why dynamic allocation is useful: the number of elements is entered at runtime.

---

# 20. Common pointer bugs and how to avoid them

Pointers are powerful, but using an invalid pointer can cause undefined behavior. The program may crash, print unexpected values, corrupt data, or appear to work before failing in another run.

## 20.1 Wild or uninitialized pointer

A pointer declared without an initial value is not automatically a null pointer.

```c
int *ptr;
*ptr = 10;  // WRONG
```

Correct:

```c
int value = 0;
int *ptr = &value;
*ptr = 10;
```

Or initialize the pointer to `NULL` if no object is assigned yet.

## 20.2 NULL pointer dereference

```c
int *ptr = NULL;
printf("%d", *ptr);  // WRONG
```

Check the pointer before dereferencing it:

```c
if (ptr != NULL)
{
    printf("%d", *ptr);
}
```

## 20.3 Dangling pointer

A dangling pointer refers to an object whose lifetime has ended or memory that has already been released.

Example:

```c
int *ptr = malloc(sizeof *ptr);

if (ptr == NULL)
{
    return 1;
}

*ptr = 50;
free(ptr);

// ptr is now dangling: do not dereference or free it again.
```

A simple precaution after releasing memory is:

```c
ptr = NULL;
```

This only clears this pointer variable. Any other pointer that referred to the same released object is still dangling.

## 20.4 Returning the address of a local variable

Incorrect:

```c
int *getNumber(void)
{
    int number = 100;
    return &number;  // WRONG
}
```

`number` stops existing when the function returns. The returned pointer would refer to an object whose lifetime has ended.

A safe alternative is to let the caller provide the storage:

```c
#include <stdio.h>

void getNumber(int *out)
{
    *out = 100;
}

int main(void)
{
    int number;
    getNumber(&number);
    printf("%d\n", number);
    return 0;
}
```

Another approach is to allocate memory dynamically and clearly define who is responsible for calling `free()`.

## 20.5 Memory leak

A memory leak happens when allocated memory is no longer reachable but has not been released.

```c
int *ptr = malloc(5 * sizeof *ptr);

if (ptr == NULL)
{
    return 1;
}

ptr = malloc(10 * sizeof *ptr);  // WRONG: loses the first allocation
```

The first block is now unreachable. It cannot be freed using the overwritten pointer.

Release the first block before replacing the pointer, or use a temporary pointer when resizing with `realloc()`.

## 20.6 Double free

```c
int *ptr = malloc(sizeof *ptr);

if (ptr == NULL)
{
    return 1;
}

free(ptr);
free(ptr);  // WRONG: double free
```

A block must not be freed more than once. After freeing, set the pointer to `NULL` to make a later `free(ptr)` harmless for that variable, but do not assume this fixes other aliases.

## 20.7 Out-of-bounds pointer access

```c
int arr[] = {10, 20, 30};
int *ptr = arr;

printf("%d", *(ptr + 5));  // WRONG: outside the array
```

Only access indexes from `0` through `n - 1`.

## 20.8 Incorrect pointer type

```c
float price = 10.5f;
int *ptr = (int *)&price;

printf("%d", *ptr);  // Not a valid way to read price as an int
```

Use a pointer type that matches the actual object type. Reinterpreting an object's stored representation through an incompatible pointer can violate alignment and effective-type/aliasing rules.

### Pointer safety checklist

Before dereferencing a pointer, ask:

1. Has the pointer been initialized?
2. Does it point to a live object?
3. Is the pointer non-null when a target is required?
4. Is the pointed-to type correct?
5. Is the access within the object's bounds?
6. Has the memory already been freed?
7. Does the object remain alive for the whole time the pointer is used?

---

# 21. Practical pointer programs

The following examples combine the concepts from this guide.

## Program 1: Print an integer using a pointer

```c
#include <stdio.h>

int main(void)
{
    int number = 45;
    int *ptr = &number;

    printf("Value = %d\n", *ptr);
    printf("Address = %p\n", (void *)ptr);

    return 0;
}
```

## Program 2: Update an integer using a pointer

```c
#include <stdio.h>

int main(void)
{
    int number = 10;
    int *ptr = &number;

    *ptr = *ptr + 5;

    printf("Updated value = %d\n", number);

    return 0;
}
```

## Program 3: Find the sum of an array using pointers

```c
#include <stdio.h>

int arraySum(const int *ptr, int n)
{
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += *(ptr + i);
    }

    return sum;
}

int main(void)
{
    int arr[] = {10, 20, 30, 40};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("Sum = %d\n", arraySum(arr, n));

    return 0;
}
```

Output:

```text
Sum = 100
```

## Program 4: Find the largest element using a pointer

```c
#include <stdio.h>

int findLargest(const int *ptr, int n)
{
    int largest = *ptr;

    for (int i = 1; i < n; i++)
    {
        if (*(ptr + i) > largest)
        {
            largest = *(ptr + i);
        }
    }

    return largest;
}

int main(void)
{
    int arr[] = {12, 45, 7, 89, 23};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("Largest = %d\n", findLargest(arr, n));

    return 0;
}
```

The function expects `n > 0`, because it reads the first element to initialize `largest`.

## Program 5: Reverse an array using two pointers

```c
#include <stdio.h>

void reverseArray(int *left, int *right)
{
    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;

        left++;
        right--;
    }
}

int main(void)
{
    int arr[] = {10, 20, 30, 40, 50};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    reverseArray(arr, arr + n - 1);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}
```

Output:

```text
50 40 30 20 10
```

This is the two-pointer technique used in many array and string problems.

## Program 6: Count even and odd values using pointer traversal

```c
#include <stdio.h>

int main(void)
{
    int arr[] = {10, 15, 22, 33, 40, 51};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    int even = 0;
    int odd = 0;

    int *ptr = arr;
    int *end = arr + n;

    while (ptr < end)
    {
        if (*ptr % 2 == 0)
        {
            even++;
        }
        else
        {
            odd++;
        }

        ptr++;
    }

    printf("Even = %d\n", even);
    printf("Odd = %d\n", odd);

    return 0;
}
```

## Program 7: Allocate an array and find its maximum

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    printf("Enter number of elements: ");

    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid size\n");
        return 1;
    }

    int *arr = malloc((size_t)n * sizeof *arr);

    if (arr == NULL)
    {
        printf("Allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter element %d: ", i + 1);

        if (scanf("%d", &arr[i]) != 1)
        {
            printf("Invalid input\n");
            free(arr);
            return 1;
        }
    }

    int largest = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > largest)
        {
            largest = arr[i];
        }
    }

    printf("Largest = %d\n", largest);

    free(arr);
    arr = NULL;

    return 0;
}
```

---

# 22. Function pointers – an introduction

A function pointer stores the address of a function. This is a more advanced pointer topic and is useful for callbacks, event handling, and selecting operations at runtime.

Example:

```c
#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int (*operation)(int, int) = add;

    printf("Result = %d\n", operation(10, 20));

    return 0;
}
```

Output:

```text
Result = 30
```

Understand the declaration:

```c
int (*operation)(int, int);
```

`operation` is a pointer to a function that accepts two `int` arguments and returns an `int`.

A simple practical example is selecting a calculator operation:

```c
#include <stdio.h>

int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }

int main(void)
{
    int (*operation)(int, int) = NULL;
    char choice;
    int a = 12;
    int b = 4;

    printf("Choose +, -, or *: ");
    if (scanf(" %c", &choice) != 1)
    {
        return 1;
    }

    if (choice == '+')
    {
        operation = add;
    }
    else if (choice == '-')
    {
        operation = subtract;
    }
    else if (choice == '*')
    {
        operation = multiply;
    }
    else
    {
        printf("Invalid operation\n");
        return 1;
    }

    printf("Result = %d\n", operation(a, b));

    return 0;
}
```

---

# 23. Important pointer interview questions

## Q1. What is a pointer?

A pointer is a variable that stores the address of an object or function. The pointer type determines how the pointed-to object is accessed.

## Q2. What is the difference between `&` and `*`?

- `&` obtains the address of an object.
- `*` in an expression dereferences a pointer to access the pointed-to object.
- `*` in a declaration indicates that a variable is a pointer.

## Q3. What is a NULL pointer?

A pointer value that is guaranteed not to point to an object or function. It can represent the absence of a valid target.

## Q4. What is a wild pointer?

An informal term for an uninitialized pointer containing an indeterminate value.

## Q5. What is a dangling pointer?

A pointer that refers to an object whose lifetime has ended or memory that has been released.

## Q6. What is a void pointer?

A generic object pointer that can hold the address of an object of any type. It must be converted to an appropriate object pointer type before dereferencing.

## Q7. What is a double pointer?

A pointer to another pointer. It is useful when a function must modify a caller's pointer variable or work with arrays of pointers.

## Q8. What is pointer arithmetic?

Operations such as incrementing, decrementing, and adding an integer to a pointer. Valid arithmetic is constrained to an array object and its one-past position.

## Q9. Are arrays and pointers the same?

No. In many expressions, an array converts to a pointer to its first element, but an array is an object containing its elements while a pointer is a separate variable that stores an address.

## Q10. What is the difference between `malloc()` and `calloc()`?

`malloc()` allocates a specified number of bytes without initializing the contents. `calloc()` allocates space for a number of elements and sets all allocated bytes to zero.

## Q11. What does `realloc()` do?

It changes the size of an existing dynamically allocated block. It may move the block, so use a temporary pointer to check whether resizing succeeded.

## Q12. Why should dynamically allocated memory be freed?

To release memory that is no longer needed and prevent memory leaks during the program's lifetime.

## Q13. Can a function return a pointer?

Yes, but the returned pointer must refer to an object that remains alive and valid after the function returns. Do not return the address of an automatic local variable.

## Q14. What is the difference between `int *ptr` and `int **ptr`?

`int *ptr` points to an integer. `int **ptr` points to a pointer that points to an integer.

## Q15. What is the difference between `const int *ptr` and `int *const ptr`?

`const int *ptr` prevents modification of the pointed-to integer through `ptr`. `int *const ptr` prevents changing the address stored in `ptr` after initialization.

---

# 24. Practice exercises

Try solving these before looking at the solutions. Use a compiler and test normal, boundary, and invalid inputs where appropriate.

## Level 1 – Pointer fundamentals

1. Declare an integer and a pointer to it. Print the value, address, and dereferenced value.
2. Update a variable from `10` to `100` using only its pointer.
3. Declare pointers to `char`, `float`, and `double`. Print the addresses of their variables.
4. Initialize a pointer to `NULL` and check it before use.
5. Write a program that prints the size of an integer, a pointer to integer, and a character pointer.
6. Use a pointer to print the first and last element of an array.
7. Traverse an integer array using `ptr++` rather than an index.

## Level 2 – Functions and arrays

8. Swap two numbers using pointer parameters.
9. Write a function that adds 10 to a caller's integer.
10. Find the sum of an array using pointer arithmetic.
11. Find the minimum and maximum of an array using pointer parameters.
12. Reverse an array using two pointers.
13. Count even and odd values using pointer traversal.
14. Copy one integer array into another using pointers.
15. Compare two arrays element by element using pointers.

## Level 3 – Strings and double pointers

16. Print a string character by character using a `char *`.
17. Find string length without `strlen()` using a pointer.
18. Reverse a string using two character pointers.
19. Convert lowercase letters to uppercase using a pointer.
20. Create a function that changes a pointer to point to a different integer using `int **`.
21. Create a function that allocates an integer and returns its address through an `int **` parameter.
22. Explain why returning the address of a local variable is unsafe.

## Level 4 – Dynamic memory

23. Ask the user for `n`, allocate an integer array using `malloc()`, and print its elements.
24. Allocate an array using `calloc()` and display its initial values.
25. Read three values, resize the array to five values using `realloc()`, and read two more values.
26. Build a dynamic marks analyzer that calculates total, average, minimum, and maximum.
27. Allocate a string buffer dynamically and read a line safely within its capacity.
28. Write a function that receives a pointer and releases its allocated memory, then explain why a pointer-to-pointer is needed if the caller's pointer must also be set to `NULL`.

## Level 5 – DSA and data structures

29. Implement a linked list node using a self-referential structure.
30. Insert a node at the beginning of a linked list.
31. Traverse and print a linked list.
32. Search for a value in a linked list.
33. Delete the first node of a linked list and release its memory.
34. Reverse a singly linked list iteratively.
35. Implement a dynamic array that doubles its capacity when it becomes full.

---

# 25. Selected practice solutions

## Solution 1: Print value and address

```c
#include <stdio.h>

int main(void)
{
    int value = 25;
    int *ptr = &value;

    printf("Value = %d\n", value);
    printf("Address = %p\n", (void *)&value);
    printf("Pointer stores = %p\n", (void *)ptr);
    printf("Dereferenced value = %d\n", *ptr);

    return 0;
}
```

## Solution 2: Add 10 using a pointer

```c
#include <stdio.h>

void addTen(int *number)
{
    *number += 10;
}

int main(void)
{
    int value = 25;

    addTen(&value);

    printf("Updated value = %d\n", value);

    return 0;
}
```

## Solution 3: Copy an array using pointers

```c
#include <stdio.h>

void copyArray(const int *source, int *destination, int n)
{
    for (int i = 0; i < n; i++)
    {
        *(destination + i) = *(source + i);
    }
}

int main(void)
{
    int source[] = {10, 20, 30, 40};
    int n = (int)(sizeof(source) / sizeof(source[0]));
    int destination[4];

    copyArray(source, destination, n);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", destination[i]);
    }

    return 0;
}
```

## Solution 4: String length using a pointer

```c
#include <stdio.h>

int stringLength(const char *str)
{
    int count = 0;

    while (*str != '\0')
    {
        count++;
        str++;
    }

    return count;
}

int main(void)
{
    char text[] = "Pointers";

    printf("Length = %d\n", stringLength(text));

    return 0;
}
```

## Solution 5: Reverse a string using pointers

```c
#include <stdio.h>
#include <string.h>

void reverseString(char *str)
{
    if (str == NULL)
    {
        return;
    }

    size_t length = strlen(str);

    if (length == 0)
    {
        return;
    }

    char *left = str;
    char *right = str + length - 1;

    while (left < right)
    {
        char temp = *left;
        *left = *right;
        *right = temp;

        left++;
        right--;
    }
}

int main(void)
{
    char text[] = "pointer";

    reverseString(text);

    printf("%s\n", text);

    return 0;
}
```

## Solution 6: Change a caller's pointer using a double pointer

```c
#include <stdio.h>

void pointToValue(int **ptr, int *value)
{
    *ptr = value;
}

int main(void)
{
    int first = 10;
    int second = 50;

    int *ptr = &first;

    printf("Before = %d\n", *ptr);

    pointToValue(&ptr, &second);

    printf("After = %d\n", *ptr);

    return 0;
}
```

## Solution 7: Allocate and initialize an array

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    printf("Enter array size: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid size\n");
        return 1;
    }

    int *arr = calloc((size_t)n, sizeof *arr);

    if (arr == NULL)
    {
        printf("Allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter element %d: ", i + 1);

        if (scanf("%d", &arr[i]) != 1)
        {
            printf("Invalid input\n");
            free(arr);
            return 1;
        }
    }

    printf("Array: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    arr = NULL;

    return 0;
}
```

## Solution 8: Safely resize a dynamic array

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t oldCount = 3;
    size_t newCount = 5;

    int *arr = malloc(oldCount * sizeof *arr);

    if (arr == NULL)
    {
        return 1;
    }

    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;

    int *temp = realloc(arr, newCount * sizeof *arr);

    if (temp == NULL)
    {
        free(arr);
        return 1;
    }

    arr = temp;

    arr[3] = 40;
    arr[4] = 50;

    for (size_t i = 0; i < newCount; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    arr = NULL;

    return 0;
}
```

---

# 26. Mini project: Dynamic Student Marks Manager

## Problem statement

Build a program that stores marks for a user-defined number of students. The number of students is not known until the program runs, so the program must allocate memory dynamically.

## Requirements

1. Ask the user for the number of students.
2. Allocate memory for that many integer marks.
3. Read every student's marks.
4. Display all marks.
5. Calculate total and average.
6. Find the highest and lowest marks.
7. Ask whether the user wants to add more students.
8. Resize the allocated array with `realloc()` when additional capacity is needed.
9. Release all allocated memory before exiting.

## Starter structure

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *marks = NULL;
    size_t count = 0;
    size_t capacity = 0;

    /* Read the initial number of students. */
    /* Allocate memory. */
    /* Read marks. */
    /* Display total, average, minimum, and maximum. */
    /* Add students by resizing with realloc(). */
    /* Free allocated memory before exiting. */

    free(marks);
    marks = NULL;

    return 0;
}
```

### Design hint

Keep two separate values:

- `count`: how many marks are actually stored.
- `capacity`: how many marks can fit in the currently allocated block.

When `count == capacity`, increase the capacity, allocate a larger block with `realloc()`, and only update the original pointer after success.

---

# 27. Quick revision sheet

| Topic | Syntax / key point |
|---|---|
| Pointer declaration | `int *ptr;` |
| Store address | `ptr = &number;` |
| Dereference | `*ptr` |
| Print address | `printf("%p", (void *)ptr);` |
| Null pointer | `int *ptr = NULL;` |
| Next array element | `ptr++` |
| Element at offset | `*(ptr + i)` |
| Pointer to pointer | `int **ptr;` |
| Pointer to character | `char *ptr;` |
| Pointer to structure member | `ptr->member` |
| Generic object pointer | `void *ptr;` |
| Allocate memory | `malloc(n * sizeof *ptr)` |
| Zeroed allocation | `calloc(n, sizeof *ptr)` |
| Resize allocation | `realloc(ptr, newSize)` |
| Release allocation | `free(ptr); ptr = NULL;` |
| Read-only through pointer | `const int *ptr` |
| Fixed pointer address | `int *const ptr` |

## Five rules to remember

1. A pointer stores an address; dereferencing accesses the object at that address.
2. Never dereference an uninitialized or null pointer.
3. Keep pointer arithmetic within the same array object, allowing a one-past pointer only as an end marker.
4. Never use a pointer after the object it refers to has gone out of lifetime or its allocated memory has been freed.
5. Every successfully allocated block should have a clear ownership and release plan.

---

# 28. Suggested compilation and practice setup

Use a C compiler such as GCC or Clang. A useful command is:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g pointers.c -o pointers
./pointers
```

Warnings help identify mistakes before they become difficult bugs. During practice, compile each example separately and change the inputs to test different cases.

For memory-related debugging, tools such as AddressSanitizer can help detect out-of-bounds accesses, use-after-free, and other memory errors when supported by the compiler:

```bash
gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined pointers.c -o pointers
./pointers
```

Sanitizers are debugging aids; a program that runs without a sanitizer report is not automatically proven correct.

---

**End of guide – C Pointers**
