// Your code here
#include <limits.h>
#include <float.h>
#include <stdio.h>

int main(int argc, char *argv[]) {

    printf("ints    :");
    printf("%14d", INT_MIN);
    printf(" to");
    printf("%14d\n", INT_MAX);

    printf("floats  :");
    printf("%14e", FLT_MIN);
    printf(" to");
    printf("%14e\n", FLT_MAX);

    printf("doubles :");
    printf("%14e", DBL_MIN);
    printf(" to");
    printf("%14e\n", DBL_MAX);

    return 0;
}