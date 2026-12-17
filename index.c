#include <stdio.h>
#include <stdbool.h>

int main()
{
    int age = 16;
    bool haveVoterCard = false;

    if(age >= 18 || haveVoterCard){
        printf("I can vote"); 
    } else {
        printf("I can not vote.");
    }
}