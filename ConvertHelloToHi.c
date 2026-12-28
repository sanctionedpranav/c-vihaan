#include <stdio.h>
#include <string.h>

int main(){
    char str[] = "Hello Pranav Hello Vihaan";
    char result[100];

    int i = 0;
    int j = 0;
    
    while(str[i] != '\0'){
        if(strncmp(&str[i], "Hello", 5) == 0){
            result[j++] = 'H';
            result[j++] = 'i';

            i = i + 5;
        }
        else {
            result[j++] = str[i];
            i++;
        }

        result[j] = '\0';

    }
    printf("%s\n", result);
}