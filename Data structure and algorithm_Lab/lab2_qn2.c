/* lab2_qn2.c - Convert infix expressions to postfix using a stack.
#   Supports operands (A-Z, a-z, 0-9), parentheses and operators ^,*,/,+,-. */
#include <stdio.h>
#include <string.h>

#define SIZE 100

char stack[SIZE];
int top = -1;

// Stack Operations
void push(char ch) {
    if (top < SIZE - 1) {
        stack[++top] = ch;
    } else {
        printf("Stack overflow\n");
    }
}

char pop() {
    if (top >= 0) {
        return stack[top--];
    } else {
        return '\0'; // Stack underflow
    }
}

char peek() {
    if (top >= 0)
        return stack[top];
    else
        return '\0';
}

int isEmpty() {
    return top == -1;
}

// Precedence Function
int precedence(char op) {
    if (op == '^')
        return 3;
    else if (op == '*' || op == '/')
        return 2;
    else if (op == '+' || op == '-')
        return 1;
    else
        return 0;
}

// Check if character is operator
int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

// Check if character is an operand (A-Z, a-z, 0-9)
int isOperand(char ch) {
    return (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

// Main Conversion Function
void infixToPostfix(char* infix, char* postfix) {
    int i = 0, k = 0;
    char token;

    while ((token = infix[i++]) != '\0') {
        if (isOperand(token)) {
            postfix[k++] = token;
        } else if (token == '(') {
            push(token);
        } else if (token == ')') {
            while (!isEmpty() && peek() != '(') {
                postfix[k++] = pop();
            }
            pop(); // Remove '('
        } else if (isOperator(token)) {
            while (!isEmpty() && precedence(token) <= precedence(peek())) {
                postfix[k++] = pop();
            }
            push(token);
        }
    }

    while (!isEmpty()) {
        postfix[k++] = pop();
    }

    postfix[k] = '\0'; // Null-terminate the postfix expression
}

int main() {
    char infix[SIZE], postfix[SIZE];

    printf("Enter infix expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix expression: %s\n", postfix);

    return 0;
}
