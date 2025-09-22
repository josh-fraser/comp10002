#include <stdio.h>
#include <stdlib.h>

#define DISTFACTOR 1.609
#define MASSFACTOR 0.454

int main(int argc, char *argv[]) {
    double input, output;
    char input_type;
    printf("Enter a quantity: ");
    if (scanf("%lf%c", &input, &input_type) != 2) {
        exit(EXIT_FAILURE);
    }

    if (input_type == 'F') {
        output = (input - 32) * 5 / 9;
        printf("The temperature %.1lfF converts to %.1lfC\n", input, output);
    } else if (input_type == 'C') {
        output = (input * 9 / 5) + 32;
        printf("The temperature %.1lfC converts to %.1lfF\n", input, output);
    } else if (input_type == 'M') {
        output = input * DISTFACTOR;
        printf("The distance %.1lf miles converts to %.1lf kilometers\n", input, output);
    } else if (input_type == 'K') {
        output = input / DISTFACTOR;
        printf("The distance %.1lf kilometers converts to %.1lf miles\n", input, output);
    } else if (input_type == 'P') {
        output = input * MASSFACTOR;
        printf("The mass %.1lf pounds converts to %.1lf kilograms\n", input, output);
    } else if (input_type == 'G') {
        output = input / MASSFACTOR;
        printf("The mass %.1lf kilograms converts to %.1lf pounds\n", input, output);
    } else {
        printf("Invalid unit\n");
    }

    return 0;
}