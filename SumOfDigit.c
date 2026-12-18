#include <stdio.h>

int main(){
    int num = 12345;
    int sum = 0;

    while(num != 0){
        int lastDigit = num % 10;
        sum += lastDigit;
        num /= 10;
    }

    printf("%d\n ", sum);
}