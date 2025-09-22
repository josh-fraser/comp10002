// Your code here
#include <stdio.h>

int main(int argc, char *argv[]) {
    int d, m, y;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int day_within_year = 0;

    printf("Enter date in dd/mm/yyyy format: ");

    if (scanf("%d/%d/%d", &d, &m, &y) != 3) {
        printf("Invalid date\n");
        return 0;
    }

    // Check if leap year
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
        days[1] = 29;
    }

    for (int i = 0; i < m - 1; i++) {
        day_within_year += days[i];
    }
    
    day_within_year += d;

    printf("%02d/%02d/%04d is day number %d in the year\n", d, m, y, day_within_year);

    return 0;
}