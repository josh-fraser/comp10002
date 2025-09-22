/* Figure 1.2: A second C program -- reads and adds a set of values.
 */
#include <stdio.h>

int
main(int argc, char *argv[]) {
    int sum;  /* the running sum */
    int next; /* the next value to be added */
    float count;
    float mean;

    sum = 0;
    count = 0;

    /* get the numbers one by one */
    while (scanf("%d", &next) == 1) {
        sum = sum + next;
        count = count + 1;
    }

    mean = sum / count;

    /* and print their sum */
    printf("The sum of the numbers is %d\n", sum);
    printf("The mean of the numbers is %f\n", mean);
    return 0;
}