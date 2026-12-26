#include <stdio.h>
#include <string.h>

void convertToUpper(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - 32;
        }
    }
}

int main()
{
    char name[] = "pranav";

    printf("%s", name);

    convertToUpper(name);

    printf("%s", name);

    return 0;
}