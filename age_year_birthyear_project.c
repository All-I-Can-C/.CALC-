#include <stdio.h>

int main(){

    int age = 0;
    int year = 2026;
    int birthyear = 0;

    printf("enter your age:  ");
    scanf("%d", &age);

    birthyear = year - age;

    printf("You are %d years old.\n", age);
    printf("the year is %d!\n", year);
    printf("you were born in %d.", birthyear);

    return 0;
}