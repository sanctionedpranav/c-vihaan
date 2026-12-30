// #include <stdio.h>

// int main(void)
// {
//     int age = 21;

//     printf("Value of age: %d\n", age);
//     printf("Address of age: %p\n", &age);

//     return 0;
// }

// #include <stdio.h>

// int main(void)
// {
//     int age = 21;
//     int *ptr = &age;

//     printf("age = %d\n", age);
//     printf("address of age = %p\n", &age);
//     printf("ptr stores = %p\n", ptr);
//     printf("value through ptr = %d\n", *ptr);

//     return 0;
// }

// #include <stdio.h>

// int main()
// {
//     int number = 100;
//     char grade = 'A';
//     float price = 49.5f;

//     printf("number address: %p\n", &number);
//     printf("grade address:  %p\n", &grade);
//     printf("price address:  %p\n", &price);

//     return 0;
// }

// #include <stdio.h>

// int main(void)
// {
//     int number = 100;
//     int *ptr = &number;

//     *ptr = 500;

//     printf("number = %d\n", number);
//     printf("*ptr = %d\n", *ptr);

//     return 0;
// }

// #include <stdio.h>

// int main()
// {
// int arr[] = {10, 20, 30, 40};
// int *ptr = arr;

// printf("*ptr = %d\n", *ptr);

// ptr++;
// printf("After ptr++: %d\n", *ptr);

// ptr++;
// printf("After another ptr++: %d\n", *ptr);

// ptr--;
// printf("After ptr--: %d\n", *ptr);

// return 0;

//     int arr[] = {10, 20, 30, 40};
//     int *ptr = arr;

//     ptr = ptr + 1;

//     printf("%d", *ptr);
// }

// #include <stdio.h>

// int main(void)
// {
//     int number = 50;
//     int *ptr = &number;
//     int **doublePtr = &ptr;

//     printf("number = %d\n", number);
//     printf("*ptr = %d\n", *ptr);
//     printf("**doublePtr = %d\n", **doublePtr);

//     **doublePtr = 100;

//     printf("After update: number = %d\n", number);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>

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