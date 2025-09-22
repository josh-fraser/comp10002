#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    double variable;
    variable = -1.0/0.0;

    printf("Value of variable: %lf\n", variable);
    return 0;
}