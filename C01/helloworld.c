/* test */

#include <stdio.h>

int main(int argc, char *argv[]) {
    double output = 1 && - 2 * - 3 - 4 < 5 && 6 <= 7 >= 8 != 9 / 10 > ! 11;
    printf("%lf", output);
    return 0;
}