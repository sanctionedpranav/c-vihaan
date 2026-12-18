#include <stdio.h>

int main()
{
    // for (int i = 0; i < 3; i++)
    // {
    //     for (int j = 0; j < 3; j++){
    //         printf("%d%d\n", i, j);
    //     }
    // }

    // While LOOP

    int num = 12345;

    while (num != 0)
    {
        int lastDigit = num % 10;

        printf("%d\n", lastDigit);

        num = num / 10;
    }
}