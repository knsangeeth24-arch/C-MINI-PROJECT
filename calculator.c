#include <stdio.h>
#include <limits.h>

#define MAX_EXPONENT  100
#define MAX_FACTORIAL 20


void showMenu(void);
int  readNumber(const char *prompt, double *value);
int  readInteger(const char *prompt, int *value);
int  basicOperation(int choice);
int  modulusOperation(void);
int  powerOperation(void);
int  factorialOperation(void);
double power(double base, int exponent);
long long factorial(int n);

void showMenu(void)
{
    printf("\n===== MENU-DRIVEN CALCULATOR =====\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Modulus\n");
    printf("6. Power\n");
    printf("7. Factorial\n");
    printf("8. Exit\n");
}


int readNumber(const char *prompt, double *value)
{
    char line[100];
    char extra;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;                       
        if (sscanf(line, "%lf %c", value, &extra) == 1)
            return 1;
        printf("Error: please enter a valid number.\n");
    }
}


int readInteger(const char *prompt, int *value)
{
    double number;

    while (readNumber(prompt, &number)) {
        if (number >= INT_MIN && number <= INT_MAX && number == (int)number) {
            *value = (int)number;
            return 1;
        }
        printf("Error: please enter a whole number.\n");
    }
    return 0;
}


int basicOperation(int choice)
{
    double a, b, result = 0;
    char symbol = '+';

    if (!readNumber("Enter first number : ", &a) ||
        !readNumber("Enter second number: ", &b))
        return 0;

    switch (choice) {
    case 1: result = a + b; symbol = '+'; break;
    case 2: result = a - b; symbol = '-'; break;
    case 3: result = a * b; symbol = '*'; break;
    case 4:
        if (b == 0) {
            printf("Error: cannot divide by zero.\n");
            return 0;
        }
        result = a / b;
        symbol = '/';
        break;
    }
    printf("Result: %.10g %c %.10g = %.10g\n", a, symbol, b, result);
    return 1;
}


int modulusOperation(void)
{
    int a, b, result;

    if (!readInteger("Enter first number : ", &a) ||
        !readInteger("Enter second number: ", &b))
        return 0;

    if (b == 0) {
        printf("Error: cannot divide by zero.\n");
        return 0;
    }
    result = (b == -1) ? 0 : a % b;         
    printf("Result: %d %% %d = %d\n", a, b, result);
    return 1;
}


double power(double base, int exponent)
{
    double result = 1;
    int i;
    int times = (exponent < 0) ? -exponent : exponent;

    for (i = 1; i <= times; i++)
        result *= base;

    return (exponent < 0) ? 1 / result : result;
}

int powerOperation(void)
{
    double base;
    int exponent;

    if (!readNumber("Enter base    : ", &base) ||
        !readInteger("Enter exponent: ", &exponent))
        return 0;

    if (exponent < -MAX_EXPONENT || exponent > MAX_EXPONENT) {
        printf("Error: exponent must be from -%d to %d.\n",
               MAX_EXPONENT, MAX_EXPONENT);
        return 0;
    }
    if (base == 0 && exponent < 0) {
        printf("Error: zero cannot have a negative exponent.\n");
        return 0;
    }
    printf("Result: %.10g ^ %d = %.10g\n", base, exponent,
           power(base, exponent));
    return 1;
}

long long factorial(int n)
{
    long long result = 1;
    int i;

    for (i = 2; i <= n; i++)
        result *= i;

    return result;
}

int factorialOperation(void)
{
    int n;

    if (!readInteger("Enter a whole number: ", &n))
        return 0;

    if (n < 0 || n > MAX_FACTORIAL) {
        printf("Error: number must be from 0 to %d.\n", MAX_FACTORIAL);
        return 0;
    }
    printf("Result: %d! = %lld\n", n, factorial(n));
    return 1;
}

int main(void)
{
    int choice;
    int count = 0;                          

    do {
        showMenu();
        if (!readInteger("Enter your choice: ", &choice))
            break;

        switch (choice) {
        case 1:
        case 2:
        case 3:
        case 4: count += basicOperation(choice); break;
        case 5: count += modulusOperation();     break;
        case 6: count += powerOperation();       break;
        case 7: count += factorialOperation();   break;
        case 8:
            printf("Calculations done: %d\n", count);
            printf("Thank you.\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 8);

    return 0;
}
