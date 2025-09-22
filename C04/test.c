#include <stdio.h>

int main(int argc, char *argv[]) {
    int n = 3, s;
    for (s=0; n>0; n--) s += n*n;
    printf("%d\n",s);
    return 0;


}