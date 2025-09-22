#include <stdio.h>

int main(int argc, char *argv[]) {
    int amount;

    printf("Enter amount in cents: ");
    if (scanf("%02d", &amount) != 1) {
        printf("Invalid input\n");
    }

    printf("The coins required to make %d cents are:\n", amount);

    while (amount != 0) {
        if (amount - 50 >= 0) {
            printf("give a 50c coin\n");
            amount = amount - 50;
            continue;
        }
        if (amount - 20 >= 0) {
            printf("give a 20c coin\n");
            amount = amount - 20;
            continue;
        }
        if (amount - 10 >= 0) {
            printf("give a 10c coin\n");
            amount = amount - 10;
            continue;
        }
        if (amount - 5 >= 0) {
            printf("give a  5c coin\n");
            amount = amount - 5;
            continue;
        }
        if (amount - 2 >= 0) {
            printf("give a  2c coin\n");
            amount = amount - 2;
            continue;
        }
        if (amount == 1) {
            printf("give a  1c coin\n");
            amount = amount - 1;
            continue;
        }
    }

    printf("amount remaining: 0c\n");
    return 0;
}