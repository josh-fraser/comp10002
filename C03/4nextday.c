#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    int d, m, y;
    printf("Enter a date in dd/mm/yyyy format: ");

    if (scanf("%d/%d/%d", &d, &m, &y) != 3) {
        printf("Invalid date\n");
        return 0;
    }
    printf("The date today is: %02d/%02d/%04d\n", d, m, y);

    // check for feb 28, then check if leap year. either 1st of march or 29th
    // check for end of month
    // if end of month check for end of year 
    // else just increment day

    if (m == 2 && (d == 28 || d == 29)) {
        if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
            if (d == 28) {
                printf("The date tomorrow is: %02d/%02d/%04d\n", d+1, m, y);
                return 0;
            } else {
                printf("The date tomorrow is: %02d/%02d/%04d\n", 1, 3, y);
                return 0;
            }  
        } else {
            if (d == 28) {
                printf("The date tomorrow is: %02d/%02d/%04d\n", 1, 3, y);
                return 0;
            } else {
                printf("Invalid date\n");
                return 0;
            } 
        }
    } else if (d == 30 && (m == 4 || m == 6 || m == 9 || m == 11)) {
        printf("The date tomorrow is: %02d/%02d/%04d\n", 1, m+1, y);
        return 0;
    } else if (d == 31 && (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12)) {
        if (m == 12) {
            printf("The date tomorrow is: %02d/%02d/%04d\n", 1, 1, y+1);
            return 0;
        } else {
            printf("The date tomorrow is: %02d/%02d/%04d\n", 1, m+1, y);
            return 0;
        }
    } else if (d >= 1 && d <= 30) {
        if (!(m == 2 && d == 30)) {
            printf("The date tomorrow is: %02d/%02d/%04d\n", d+1, m, y);
            return 0;
        }
    } else {
        printf("Invalid date\n");
        return 0;
    }
    return 0;
}