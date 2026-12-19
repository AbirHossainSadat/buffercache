#include <stdio.h>
#include "add.h"
#include "minus.h"

int main(void) {
    printf("Hello, World!\n");
    printf("Add: %d\n", add(10, 5));
    printf("Minus: %d\n", minus(10, 5));
    return 0;
}
