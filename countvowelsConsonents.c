#include <stdio.h>
#include <ctype.h>

int main()
{
    char str[] = "PRANAV";

    int vowel = 0;
    int consonents = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = tolower(str[i]);

        if (ch >= 'a' && ch <= 'z')
        {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
            {
                vowel++;
            }
            else
            {
                consonents++;
            }
        }
    }

    printf("Vowels are: %d\n", vowel);
    printf("Consonents are: %d", consonents);
}