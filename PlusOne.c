#include <stdio.h>

int plusOne(int digits[], int n, int result[])
{
    for (int i = n - 1; i >= 0; i--)
    {
        if (digits[i] == 9)
        {
            digits[i] = 0;
        }
        else
        {
            digits[i]++;

            for (int j = 0; j < n; j++)
            {
                result[j] = digits[j];
            }
            return n;
        }
    }

    int newSize = n + 1;

    for (int i = 0; i < newSize; i++)
    {
        result[i] = 0;
    }
    result[0] = 1;

    return newSize;
}

int main()
{
    int arr[] = {9, 9, 9};

    int n = sizeof(arr) / sizeof(arr[0]);

    int result[n + 1];

    int resultSize = plusOne(arr, n, result);

    for (int i = 0; i < resultSize; i++)
    {
        printf("%d", result[i]);

        if (i < resultSize - 1)
        {
            printf(", ");
        }
    }
}