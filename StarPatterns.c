#include <stdio.h>

int main()
{
    int n = 5;

    // for (int row = 1; row <= n; row++)
    // {
    //     for (int col = 1; col <= 2 * n - 1; col++)
    //     {
    //         if (col >= n + 1 - row && col - row <= n - 1)
    //         {
    //             printf("* ");
    //         }
    //         else
    //         {
    //             printf("  ");
    //         }
    //     }
    //     printf("\n");
    // }

    // for (int row = n - 1; row >= 1; row--)
    // {
    //     for (int col = 1; col <= 2 * n - 1; col++)
    //     {
    //         if (col >= n - row + 1 && col - row <= n - 1)
    //         {
    //             printf("* ");
    //         }
    //         else
    //         {
    //             printf("  ");
    //         }
    //     }
    //     printf("\n");
    // }

    // X Pattern

    // for (int row = 1; row <= n; row++)
    // {
    //     for (int col = 1; col <= n; col++)
    //     {
    //         if(row == col || row + col == n + 1){
    //             printf("* ");
    //         } else {
    //             printf("  ");
    //         }
    //     }
    //     printf("\n");
    // }

    // Palindromic Number Pyramid.

    // for (int row = 1; row <= n; row++)
    // {
    //     for (int col = 1; col <= 2 * n - 1; col++)
    //     {
    //         if(col >= n - row + 1 && col <= n + row - 1){
    //             if(col <= n){
    //                 printf("%d ", col + row - n);
    //             } else {
    //                 printf("%d ", row - col + n);
    //             }
    //         } else {
    //             printf("  ");
    //         }
    //     }
    //     printf("\n");
    // }

    // Reverse alphabetical triangle
    for (int row = 1; row <= n; row++)
    {
        for (int col = 1; col <= n; col++)
        {
            if (col <= row)
            {
                printf("%c ", 'A' + row - col);
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// For Square Pattern
// if(col <= n)

// For Hollow Square
// if(row == 1 || row == n || col == 1 || col == n)

// For Right angled triangle
// if(col <= row)

// Opposite right angled triangle
//