#include <stdio.h>
#include <stdbool.h>

int main() {

    float GPA = 2.5;
    float egg_price = 19.99;
    float temperature = -10.1;

    double pi = 3.14159265358979;
    double e = 2.718281828459045;

    char exam_grade = 'A';
    char greeting[] = "welcome to my first C project!";

    bool IsOnline = false;

    printf("hello %s\n", greeting);

    if (IsOnline){
        printf("you are ONLINE \n");
    }
    else{
        printf("you are OFFLINE \n");
    }
    

    printf("your GPA is %.1f\n", GPA);
    printf("eggs cost %.2f dollars\n", egg_price);
    printf("it is %.1f degrees C today\n", temperature);

    printf("the value of pi is %.14lf\n", pi);
    printf("the value of e is %.14lf\n", e);

    printf("your grade is an %c\n", exam_grade);

    return 0;
}
