// Solution I will use: sort then count
// Other option is just count directly and 
// store into an array of size of max values
// which is O(n) but requires lots of memory.

#include <stdio.h>
#include "arrayops.h"

#define MAXVALUE 1000

int main(int argc, char *argv[]) {
    /* Initialise an array to store inputs */
    int values[MAXVALUE];
    int n = read_int_array(values, MAXVALUE);
    sort_int_array(values, n);

    printf("Value   Freq\n");

    int counter = values[0];
    int frequency = 0;

    for (int i=0; i<n; i++) {
        if (values[i] == counter) {
            frequency++;
        }
        else {
            printf("%4d   %4d\n", counter, frequency);
            counter = values[i];
            frequency = 1;
        }
    }
    /*Print last value */
    printf("%4d   %4d\n", counter, frequency);


    return 0;
}