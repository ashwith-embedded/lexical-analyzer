#include <stdio.h>

// Calculate the total price
int main() {
    int quantity = 10;
    float price = 25.50;
    float total = quantity * price;

    if (total >= 100.0) {
        printf("Total is: %.2f\n", total);
    } else {
        printf("Total is less than 100\n");
    }

    for (int i = 0; i < 5; i++) {
        total = total + 10;
    }

    return 0;
}