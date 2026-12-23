#include <stdio.h>

void greet(char name[]){
    printf("Hi I am %s\n", name);
}

int main(){
    greet("Vihaan");
    greet("Pranav");
    greet("Sam");
}