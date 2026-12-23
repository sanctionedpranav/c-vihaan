#include <stdio.h>

void armstrong(int num)
{
    int duplicateNum = num;
    int count = 0;
    int armstrongNum = 0;

    while (num != 0)
    {
        num = num / 10;
        count++;
    }

    num = duplicateNum;

    // Calculate Armstrong Number
    while (num != 0)
    {
        int lastDigit = num % 10;
        int power = 1;

        for (int i = 1; i <= count; i++)
        {
            power *= lastDigit;
        }

        armstrongNum += power;

        num = num / 10;
    }

    if(armstrongNum == duplicateNum){
        printf("%d is an Armstrong Number", duplicateNum);
    } else
    {
        printf("%d is not an Armstrong Number", duplicateNum);
    }
    
}

int main()
{
    int num = 153;

    armstrong(num);
}