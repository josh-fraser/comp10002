//Your code here
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    double input, output;
    printf("Enter degrees F: ");
    if (scanf("%lf", &input) != 1) {
        exit(EXIT_FAILURE);
    }

    output = (input - 32) * 5 / 9;
    printf("In degrees C is: ");
    printf("%.1lf\n", output);

    return 0;
}