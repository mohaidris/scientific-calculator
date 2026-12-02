
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>

#define PI 3.14159265358979323846
#define MAX_INPUT 256

// Calculate factorial (0! to 20!)
unsigned long long factorial(int n) {
    unsigned long long result = 1;

    for (int i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}

// Read a line of input
int readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    return 1;
}

// Read and validate an integer
int readInteger(const char *prompt, long *value) {
    char buffer[MAX_INPUT];
    char *end;

    if (!readLine(prompt, buffer, sizeof(buffer))) {
        return -1;
    }

    errno = 0;
    long number = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (end == buffer || *end != '\0' || errno == ERANGE) {
        printf("Error: Enter a valid integer!\n");
        return 0;
    }

    *value = number;
    return 1;
}

// Read and validate a decimal number
int readDouble(const char *prompt, double *value) {
    char buffer[MAX_INPUT];
    char *end;

    if (!readLine(prompt, buffer, sizeof(buffer))) {
        return -1;
    }

    errno = 0;
    double number = strtod(buffer, &end);

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (end == buffer || *end != '\0' ||
        errno == ERANGE || !isfinite(number)) {
        printf("Error: Enter a valid finite number!\n");
        return 0;
    }

    *value = number;
    return 1;
}

// Save calculation history
void saveHistory(const char *expression, const char *result) {
    FILE *file = fopen("history.txt", "a");

    if (file == NULL) {
        printf("Warning: Could not save calculation history.\n");
        return;
    }

    fprintf(file, "%s = %s\n", expression, result);

    fclose(file);
}

// Save a decimal result to history
void saveDoubleHistory(const char *expression, double result) {
    char formattedResult[100];

    snprintf(formattedResult, sizeof(formattedResult),
             "%.4f", result);

    saveHistory(expression, formattedResult);
}

// Display calculation history
void showHistory(void) {
    FILE *file = fopen("history.txt", "r");
    char line[300];

    if (file == NULL) {
        printf("\nNo calculation history found.\n");
        return;
    }

    printf("\n========== CALCULATION HISTORY ==========\n");

    int found = 0;

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
        found = 1;
    }

    if (!found) {
        printf("No calculations recorded yet.\n");
    }

    printf("=========================================\n");

    fclose(file);
}

// Clear calculation history
void clearHistory(void) {
    char answer[MAX_INPUT];

    if (!readLine("Are you sure you want to clear history? (y/n): ",
                  answer, sizeof(answer))) {
        return;
    }

    if (tolower((unsigned char)answer[0]) != 'y') {
        printf("History was not cleared.\n");
        return;
    }

    FILE *file = fopen("history.txt", "w");

    if (file == NULL) {
        printf("Error: Could not clear history.\n");
        return;
    }

    fclose(file);

    printf("Calculation history cleared successfully!\n");
}

// Display calculator menu
void displayMenu(void) {
    printf("\n====================================\n");
    printf("       SCIENTIFIC CALCULATOR\n");
    printf("====================================\n");

    printf("1.  Addition (+)\n");
    printf("2.  Subtraction (-)\n");
    printf("3.  Multiplication (*)\n");
    printf("4.  Division (/)\n");
    printf("5.  Power (x^y)\n");
    printf("6.  Square Root\n");
    printf("7.  Modulus (%%)\n");
    printf("8.  Sine (sin)\n");
    printf("9.  Cosine (cos)\n");
    printf("10. Tangent (tan)\n");
    printf("11. Logarithm (log10)\n");
    printf("12. Natural Logarithm (ln)\n");
    printf("13. Factorial (n!)\n");
    printf("14. View Calculation History\n");
    printf("15. Clear Calculation History\n");
    printf("0.  Exit\n");

    printf("====================================\n");
}

// Main calculator program
int main(void) {
    long choice;
    double num1, num2, result, radians;
    char expression[200];

    printf("\nWelcome to the Scientific Calculator!\n");

    while (1) {
        displayMenu();

        int status = readInteger("\nEnter your choice: ", &choice);

        if (status == -1) {
            printf("\nInput ended. Exiting calculator...\n");
            break;
        }

        if (status == 0) {
            continue;
        }

        if (choice == 0) {
            printf("\nThank you for using the calculator!\n");
            break;
        }

        if (choice == 14) {
            showHistory();
            continue;
        }

        if (choice == 15) {
            clearHistory();
            continue;
        }

        if (choice < 1 || choice > 13) {
            printf("Invalid choice! Select between 0 and 15.\n");
            continue;
        }

        // Single-number operations
        if (choice == 6 || (choice >= 8 && choice <= 13)) {

            status = readDouble("Enter a number: ", &num1);

            if (status == -1) {
                break;
            }

            if (status == 0) {
                continue;
            }

            if (choice == 6) {

                if (num1 < 0) {
                    printf("Error: Cannot calculate square root "
                           "of a negative number.\n");
                    continue;
                }

                result = sqrt(num1);

                printf("Square Root: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "sqrt(%.10g)", num1);

                saveDoubleHistory(expression, result);
            }

            else if (choice >= 8 && choice <= 10) {

                radians = num1 * PI / 180.0;

                if (choice == 8) {
                    result = sin(radians);

                    printf("Sine: %.4f\n", result);

                    snprintf(expression, sizeof(expression),
                             "sin(%.10g degrees)", num1);

                    saveDoubleHistory(expression, result);
                }

                else if (choice == 9) {
                    result = cos(radians);

                    printf("Cosine: %.4f\n", result);

                    snprintf(expression, sizeof(expression),
                             "cos(%.10g degrees)", num1);

                    saveDoubleHistory(expression, result);
                }

                else {
                    if (fabs(cos(radians)) < 1e-12) {
                        printf("Error: Tangent is undefined!\n");
                    } else {
                        result = tan(radians);

                        printf("Tangent: %.4f\n", result);

                        snprintf(expression, sizeof(expression),
                                 "tan(%.10g degrees)", num1);

                        saveDoubleHistory(expression, result);
                    }
                }
            }

            else if (choice == 11) {

                if (num1 <= 0) {
                    printf("Error: Logarithm requires a "
                           "positive number!\n");
                    continue;
                }

                result = log10(num1);

                printf("Logarithm: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "log10(%.10g)", num1);

                saveDoubleHistory(expression, result);
            }

            else if (choice == 12) {

                if (num1 <= 0) {
                    printf("Error: Natural logarithm requires "
                           "a positive number!\n");
                    continue;
                }

                result = log(num1);

                printf("Natural Logarithm: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "ln(%.10g)", num1);

                saveDoubleHistory(expression, result);
            }

            else if (choice == 13) {

                if (num1 < 0 || num1 > 20 || floor(num1) != num1) {
                    printf("Error: Enter a whole number "
                           "between 0 and 20!\n");
                    continue;
                }

                unsigned long long fact = factorial((int)num1);

                printf("Factorial: %llu\n", fact);

                snprintf(expression, sizeof(expression),
                         "%.0f!", num1);

                char formattedResult[100];

                snprintf(formattedResult, sizeof(formattedResult),
                         "%llu", fact);

                saveHistory(expression, formattedResult);
            }

            continue;
        }

        // Two-number operations
        status = readDouble("Enter first number: ", &num1);

        if (status == -1) {
            break;
        }

        if (status == 0) {
            continue;
        }

        status = readDouble("Enter second number: ", &num2);

        if (status == -1) {
            break;
        }

        if (status == 0) {
            continue;
        }

        switch (choice) {

            case 1:
                result = num1 + num2;
                printf("Result: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g + %.10g", num1, num2);
                break;

            case 2:
                result = num1 - num2;
                printf("Result: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g - %.10g", num1, num2);
                break;

            case 3:
                result = num1 * num2;
                printf("Result: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g * %.10g", num1, num2);
                break;

            case 4:
                if (num2 == 0) {
                    printf("Error: Division by zero!\n");
                    continue;
                }

                result = num1 / num2;
                printf("Result: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g / %.10g", num1, num2);
                break;

            case 5:
                result = pow(num1, num2);

                if (!isfinite(result)) {
                    printf("Error: Invalid power calculation!\n");
                    continue;
                }

                printf("Power: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g ^ %.10g", num1, num2);
                break;

            case 7:
                if (num2 == 0) {
                    printf("Error: Modulus by zero!\n");
                    continue;
                }

                result = fmod(num1, num2);

                printf("Remainder: %.4f\n", result);

                snprintf(expression, sizeof(expression),
                         "%.10g %% %.10g", num1, num2);
                break;

            default:
                continue;
        }

        // Save successful two-number calculations
        if (!isfinite(result)) {
            printf("Error: Result is outside the supported range!\n");
            continue;
        }

        saveDoubleHistory(expression, result);
    }

    return 0;
}
