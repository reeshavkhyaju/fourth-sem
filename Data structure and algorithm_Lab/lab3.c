/* lab3.c - Demonstrations of recursion techniques:
    - Non-tail and tail-recursive factorial
    - Non-tail and tail-recursive sum of first n natural numbers
    - Non-tail and tail-recursive Fibonacci
    - Tower of Hanoi recursive solution
    - Tail-recursive GCD (Euclidean algorithm)

    Each function prints trace messages so the recursive calls can be followed. */
#include <stdio.h>
//FACTORIAL — NON-TAIL RECURSION
int fact_non_tail(int n) {
    printf("fact_non_tail(%d) called\n", n);
    if (n == 0) return 1;
    return n * fact_non_tail(n - 1);
}
//FACTORIAL — TAIL RECURSION
int fact_tail_helper(int n, int acc) {
    printf("fact_tail_helper(n=%d, acc=%d)\n", n, acc);
    if (n == 0) return acc;
    return fact_tail_helper(n - 1, acc * n);
}

int fact_tail(int n) {
    return fact_tail_helper(n, 1);
}

//SUM OF NATURAL NUMBERS — NON-TAIL
int sum_non_tail(int n) {
    printf("sum_non_tail(%d)\n", n);
    if (n == 0) return 0;
    return n + sum_non_tail(n - 1);
}
//SUM OF NATURAL NUMBERS — TAIL
int sum_tail_helper(int n, int acc) {
    printf("sum_tail_helper(n=%d, acc=%d)\n", n, acc);
    if (n == 0) return acc;
    return sum_tail_helper(n - 1, acc + n);
}

int sum_tail(int n) {
    return sum_tail_helper(n, 0);
}
//FIBONACCI — NON-TAIL
int fib_non_tail(int n) {
    printf("fib_non_tail(%d)\n", n);
    if (n <= 1) return n;
    return fib_non_tail(n - 1) + fib_non_tail(n - 2);
}
//FIBONACCI — TAIL
int fib_tail_helper(int n, int a, int b) {
    printf("fib_tail_helper(n=%d, a=%d, b=%d)\n", n, a, b);
    if (n == 0) return a;
    if (n == 1) return b;
    return fib_tail_helper(n - 1, b, a + b);
}

int fib_tail(int n) {
    return fib_tail_helper(n, 0, 1);
}
//TOWER OF HANOI
void tower_of_hanoi(int n, char from, char to, char aux) {
    printf("TOH call: n=%d, from=%c, to=%c, aux=%c\n", n, from, to, aux);

    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }

    tower_of_hanoi(n - 1, from, aux, to);
    printf("Move disk %d from %c to %c\n", n, from, to);
    tower_of_hanoi(n - 1, aux, to, from);
}
//CHALLENGE — GCD: Convert to Tail Recursion
int gcd_tail_helper(int a, int b) {
    printf("gcd_tail_helper(a=%d, b=%d)\n", a, b);
    if (b == 0) return a;
    return gcd_tail_helper(b, a % b);
}

int gcd_tail(int a, int b) {
    return gcd_tail_helper(a, b);
}
int main() {
    printf("\nFACTORIAL\n");
    printf("Non-Tail Factorial(5) = %d\n", fact_non_tail(5));
    printf("Tail Factorial(5)     = %d\n", fact_tail(5));

    printf("\nSUM\n");
    printf("Non-Tail Sum(5) = %d\n", sum_non_tail(5));
    printf("Tail Sum(5)     = %d\n", sum_tail(5));

    printf("\nFIBONACCI\n");
    printf("Non-Tail Fibonacci(6) = %d\n", fib_non_tail(6));
    printf("Tail Fibonacci(6)     = %d\n", fib_tail(6));

    printf("\nTOWER OF HANOI (3 DISKS)\n");
    tower_of_hanoi(3, 'A', 'C', 'B');

    printf("\nTAIL-RECURSIVE GCD\n");
    printf("GCD(48, 18) = %d\n", gcd_tail(48, 18));

    return 0;
}
