#include <stdio.h>

struct Address
{
    char city[30];
    int pinCode;
};

struct Employee
{
    int id;
    char name[30];
    struct Address address;
};

int main()
{
    struct Employee e1 = {
        501,
        "Riya",
        {"Delhi", 110001}};

    printf("Employee: %s\n", e1.name);
    printf("City: %s\n", e1.address.city);
    printf("PIN: %d\n", e1.address.pinCode);
}