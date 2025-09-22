/* Simple C program - read a set of integers and, for each 
integer, print an asterisk that integer number of times */
#include <stdio.h>

int main(int argc, char *argv[]) {
    int input;

    /*Whitespace delimeter is required after integer,
    otherwise last input isnt detected due to not conforming
    with scanfs requirements for an int.*/
    printf("Enter numbers: ");

    /* Scan characters in a loop, printing asterisks each time.*/
    while (scanf("%d", &input) == 1) {

        /* Print 2 digits, aligned right */
        printf("%2d |", input);

        /* Graph the integer using asterisks */
        for (int i = 0; i < input; i++) {
            putchar('*');
        }

        /* Insert newline after each graph line */
        putchar('\n');  
    }

    return 0;
}