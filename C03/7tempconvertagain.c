#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    double input, output;
    char input_type;
    printf("Enter a temperature: ");
    if (scanf("%lf%c", &input, &input_type) != 2) {
        exit(EXIT_FAILURE);
    }

    if (input_type == 'F') {
        output = (input - 32) * 5 / 9;
        printf("The temperature %.1lfF converts to %.1lfC\n", input, output);
    } else if (input_type == 'C') {
        output = (input * 9 / 5) + 32;
        printf("The temperature %.1lfC converts to %.1lfF\n", input, output);
    } else {
        printf("Invalid unit\n");
    }

    return 0;
}