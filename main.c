
#include <stdio.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Modulus (%%)\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 0) {
        printf("Exiting calculator...\n");
        return 0;
    }

    if (choice < 1 || choice > 7) {
        printf("Invalid choice!\n");
        return 1;
    }

    if (choice == 6) {
        printf("Enter a number: ");
        scanf("%lf", &num1);

        if (num1 < 0) {
            printf("Error: Cannot calculate square root of a negative number.\n");
        } else {
            result = sqrt(num1);
            printf("Square Root: %.2lf\n", result);
        }

        return 0;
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
                printf("Error: Division by zero!\n");
            } else {
                result = num1 / num2;
                printf("Result: %.2lf\n", result);
            }
            break;

        case 5:
            result = pow(num1, num2);
            printf("Power: %.2lf\n", result);
            break;

        case 7:
            if (num2 == 0) {
                printf("Error: Modulus by zero is not allowed!\n");
            } else {
                result = fmod(num1, num2);
                printf("Remainder: %.2lf\n", result);
            }
            break;
    }

    return 0;
}
