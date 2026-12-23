#include <stdio.h>

int main()
{
    int marks[] = {10, 25, 5, 40, 15};
    int size = sizeof(marks) / sizeof(marks[0]);
    int max = marks[0];

    for(int i = 0; i < size; i++){
        if(marks[i] > max){
            max = marks[i];
        }
    }

   printf("%d", max);
    
}