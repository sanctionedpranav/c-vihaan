#include <stdio.h>
#include <stdbool.h>

int main(){
    // Ladder If Else
    // int marks = 65;

    // if(marks > 90){
    //     printf("GRade A...");
    // } else if(marks > 80){
    //     printf("Grade B...");
    // } else if (marks > 70){
    //     printf("Grade C...");
    // } else {
    //     printf("Grade F.");
    // }


    // Nested If Else.

    int age = 18;
    bool haveVoterCard = true;

    if(age >= 18){
        if(haveVoterCard){
            printf("I can Vote....");
        }
    } else{
        printf("I can not vote.");
    }

}