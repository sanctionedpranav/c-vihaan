#include <stdio.h>

int main()
{
    int arr[] = {100, 20, 30, 40, 50};
    int size = sizeof(arr) / sizeof(arr[0]);

    int isSorted = 1;

    for (int i = 0; i < size - 1; i++)
    {
        if (arr[i] > arr[i + 1])
        {
            isSorted = 0;
            break;
        }
    }

    if (isSorted)
    {
        printf("Array is Sorted");
    }
    else
    {
        printf("Array not sorted");
    }
}