#include <stdio.h>

#define FIRST 32
#define LAST 126

int main (int argc, char *argv[]) {
    int cycles = 8;
    printf("           +0  +1  +2  +3  +4  +5  +6  +7\n");
    printf("        +--------------------------------\n");
    for (int i = FIRST; i <= LAST; i++) {
        if (i % cycles == 0) {
            printf("    %3d |",i);
        }
        printf("   %c", i);
        if ((i + 1) % cycles == 0) {
            printf("\n");
        }
    }
    printf("\n");
    return 0;
}