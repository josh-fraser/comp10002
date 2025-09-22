// Your code here
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    double a, b, c;
    double d, x1, x2;
    printf("Enter a b c: ");
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
        printf("Error in input\n");
        return 0;
    }

    printf("Equation %.1lfx^2 + %.1lfx + %.1lf = 0 has\n    ", a, b, c);

    d = b * b - 4 * a * c;
    if (a == 0 && b == 0 && c == 0) {
        printf("an infinite number of roots\n");
    } else if (d < 0){
        printf("no real roots\n");
    } else if (d == 0) {
        x1 = -b / (2 * a);
        printf("one real root: x = %.1lf\n", x1);
    } else {
        x1 = (-b + sqrt(d))/ (2 * a);
        x2 = (-b - sqrt(d))/ (2 * a);
        printf("two real roots: x1 = %.1lf, x2 = %.1lf\n", x1, x2);
    }

    return 0;
}