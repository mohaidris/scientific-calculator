
#include <stdio.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

// Calculate factorial
unsigned long long factorial(int n) {
    unsigned long long result = 1;

    for (int i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}

// Save calculation to history file
void saveHistory(const char *operation, double result) {
    FILE *file = fopen("history.txt", "a");

    if (file == NULL) {
        printf("Warning: Could not save calculation history.\n");
        return;
    }

    fprintf(file, "%s = %.4lf\n", operation, result);

    fclose(file);
}

// Display calculation history
void showHistory() {
    FILE *file = fopen("history.txt", "r");
    char line[200];

    if (file == NULL) {
        printf("\nNo calculation history found.\n");
        return;
    }

    printf("\n===== CALCULATION HISTORY =====\n");

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

// Main calculator program
int main() {
    int choice;
    double num1, num2, result;
    double radians;

    printf("\n===== SCIENTIFIC CALCULATOR =====\n");

    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Modulus (%%)\n");
    printf("8. Sine (sin)\n");
    printf("9. Cosine (cos)\n");
    printf("10. Tangent (tan)\n");
    printf("11. Logarithm (log10)\n");
    printf("12. Natural Logarithm (ln)\n");
    printf("13. Factorial (n!)\n");
    printf("14. View Calculation History\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Error: Invalid input!\n");
        return 1;
    }

    if (choice == 0) {
        printf("Exiting calculator...\n");
        return 0;
    }

    if (choice == 14) {
        showHistory();
        return 0;
    }

    if (choice < 1 || choice > 14) {
        printf("Invalid choice!\n");
        return 1;
    }

    // Single-number operations
    if (choice == 6 || (choice >= 8 && choice <= 13)) {

        printf("Enter a number: ");

        if (scanf("%lf", &num1) != 1) {
            printf("Error: Invalid number!\n");
            return 1;
        }

        if (choice == 6) {
            if (num1 < 0) {
                printf("Error: Negative number!\n");
            } else {
                result = sqrt(num1);
                printf("Square Root: %.4lf\n", result);
                saveHistory("Square Root", result);
            }
        }

        else if (choice >= 8 && choice <= 10) {

            radians = num1 * PI / 180.0;

            if (choice == 8) {
                result = sin(radians);
                printf("Sine: %.4lf\n", result);
                saveHistory("Sine", result);
            }

            else if (choice == 9) {
                result = cos(radians);
                printf("Cosine: %.4lf\n", result);
                saveHistory("Cosine", result);
            }

            else {
                if (fabs(cos(radians)) < 1e-12) {
                    printf("Error: Tangent is undefined!\n");
                } else {
                    result = tan(radians);
                    printf("Tangent: %.4lf\n", result);
                    saveHistory("Tangent", result);
                }
            }
        }

        else if (choice == 11) {
            if (num1 <= 0) {
                printf("Error: Logarithm requires a positive number!\n");
            } else {
                result = log10(num1);
                printf("Logarithm: %.4lf\n", result);
                saveHistory("Logarithm", result);
            }
        }

        else if (choice == 12) {
            if (num1 <= 0) {
                printf("Error: Natural logarithm requires a positive number!\n");
            } else {
                result = log(num1);
                printf("Natural Logarithm: %.4lf\n", result);
                saveHistory("Natural Logarithm", result);
            }
        }

        else if (choice == 13) {
            if (num1 < 0 || num1 > 170 || floor(num1) != num1) {
                printf("Error: Enter a whole number between 0 and 170!\n");
            } else {
                result = (double)factorial((int)num1);
                printf("Factorial: %.0f\n", result);
                saveHistory("Factorial", result);
            }
        }

        return 0;
    }

    // Two-number operations
    printf("Enter first number: ");

    if (scanf("%lf", &num1) != 1) {
        printf("Error: Invalid number!\n");
        return 1;
    }

    printf("Enter second number: ");

    if (scanf("%lf", &num2) != 1) {
        printf("Error: Invalid number!\n");
        return 1;
    }

    switch (choice) {

        case 1:
            result = num1 + num2;
            printf("Result: %.2lf\n", result);
            saveHistory("Addition", result);
            break;

        case 2:
            result = num1 - num2;
            printf("Result: %.2lf\n", result);
            saveHistory("Subtraction", result);
            break;

        case 3:
            result = num1 * num2;
            printf("Result: %.2lf\n", result);
            saveHistory("Multiplication", result);
            break;

        case 4:
            if (num2 == 0) {
                printf("Error: Division by zero!\n");
            } else {
                result = num1 / num2;
                printf("Result: %.2lf\n", result);
                saveHistory("Division", result);
            }
            break;

        case 5:
            result = pow(num1, num2);

            if (!isfinite(result)) {
                printf("Error: Invalid power calculation!\n");
            } else {
                printf("Power: %.2lf\n", result);
                saveHistory("Power", result);
            }
            break;

        case 7:
            if (num2 == 0) {
                printf("Error: Modulus by zero!\n");
            } else {
                result = fmod(num1, num2);
                printf("Remainder: %.2lf\n", result);
                saveHistory("Modulus", result);
            }
            break;
    }

    return 0;
}
