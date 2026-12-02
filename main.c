
#include <stdio.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 0) {
        printf("Exiting calculator...\n");
        return 0;
    }

    if (choice < 1 || choice > 4) {
        printf("Invalid choice!\n");
        return 1;
    }

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    switch (choice) {
        case 1:
            result = num1 + num2;
            printf("Result: %.2lf\n", result);
            break;

        case 2:
            result = num1 - num2;
            printf("Result: %.2lf\n", result);
            break;

        case 3:
            result = num1 * num2;
            printf("Result: %.2lf\n", result);
            break;

        case 4:
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed!\n");
            } else {
                result = num1 / num2;
                printf("Result: %.2lf\n", result);
            }
            break;
    }

    return 0;
}
