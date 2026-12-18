#include <stdio.h>

int main(){
    int pin, attempt = 0;
    int correct_pin = 1234;

    while(attempt < 3){
        printf("Enter the Pin Code: ");
        scanf("%d", &pin);

        if(pin == correct_pin){
            printf("Access Granted! ");
            return 0;
        }

        attempt++;
        printf("Wrong Pin... Attempt Left: %d\n", 3 - attempt);
    }

    printf("Card blocked! contact the bank.");

    return 1;
}