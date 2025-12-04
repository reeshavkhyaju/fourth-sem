/* lab2_qn3.c - Evaluate prefix expressions using a stack. Handles single-digit operands
#   and operators + - * / ^ (uses pow for exponent). */
#include <stdio.h>
#include <string.h>
#include <math.h>

#define SIZE 100

int stack[SIZE];
int top = -1;

// Stack operations
void push(int value) {
    if (top < SIZE - 1)
        stack[++top] = value;
    else
        printf("Stack overflow\n");
}

int pop() {
    if (top >= 0)
        return stack[top--];
    else {
        printf("Stack underflow\n");
        return 0;
    }
}

// Check if character is operator
int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

// Check if character is a digit (0�9)
int isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

// Evaluate prefix expression
int evaluatePrefix(char* expr) {
    int len = strlen(expr);

    for (int i = len - 1; i >= 0; i--) {
        char ch = expr[i];

        if (isDigit(ch)) {
            push(ch - '0');  // Convert char to int
        } else if (isOperator(ch)) {
            int op1 = pop();
            int op2 = pop();
            int result = 0;

            switch (ch) {
                case '+': result = op1 + op2; break;
                case '-': result = op1 - op2; break;
                case '*': result = op1 * op2; break;
                case '/': result = op1 / op2; break;
                case '^': result = pow(op1, op2); break;
            }

            push(result);
        }
    }

    return pop();  // Final result
}

int main() {
    char prefix[SIZE];

    printf("Enter prefix expression (e.g. -+7*45+20): ");
    scanf("%s", prefix);

    int result = evaluatePrefix(prefix);
    printf("Result of prefix expression: %d\n", result);

    return 0;
}
