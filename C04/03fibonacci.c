#include <stdio.h>

#define MAX_COUNT   20000000

int main (int argc, char *argv[]) {
    int i, n1 = 2, n2 = 3, nextNumber;
    for (i = 3; n1 <= MAX_COUNT; ++i) {
        printf("After %d days, %d spores\n", i, n1);
        nextNumber = n1 + n2;
        n1 = n2;
        n2 = nextNumber;
    }



    return 0;
}