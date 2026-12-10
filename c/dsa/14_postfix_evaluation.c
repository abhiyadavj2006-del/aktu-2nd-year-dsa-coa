/*
 * 14 - Postfix Expression Evaluation (Using a Stack)
 * ---------------------------------------------------
 * What is this?  Evaluates a POSTFIX expression (file 12), like
 * 23*4+, and prints the answer. No brackets, no precedence rules
 * -- the order of the operators IS the order of evaluation.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Stacks,
 * Applications). This is WHY postfix exists, and a classic exam
 * question, usually with a step-by-step stack trace.
 * How it works: scan left to right. A digit is pushed onto the
 * stack. An operator pops TWO numbers, applies the operator
 * (first popped = RIGHT operand, second = LEFT operand), and
 * pushes the result back. At the end, one number remains: the answer.
 *
 * Time complexity: O(n).
 * Only standard library headers are used. Demo expressions are fixed.
 * Note: single-digit operands only, so the trace stays easy to follow.
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

/* A tiny integer stack, just for this program. */
typedef struct {
    int arr[MAX];
    int top;
} IntStack;

void push(IntStack *s, int value) {
    if (s->top < MAX - 1) {
        s->arr[++(s->top)] = value;
    }
}

int pop(IntStack *s) {
    if (s->top == -1) {
        printf("Error: not enough operands!\n");
        return 0;
    }
    return s->arr[(s->top)--];
}

/* Apply one operator to two operands. */
int apply_op(char op, int left, int right) {
    if (op == '+') return left + right;
    if (op == '-') return left - right;
    if (op == '*') return left * right;
    if (op == '/') {
        if (right == 0) {
            printf("Error: division by zero!\n");
            return 0;
        }
        return left / right;
    }
    return 0;
}

/* Evaluate a postfix expression of single digits and + - * /. */
int evaluate_postfix(const char *expr) {
    IntStack s;
    int i;
    s.top = -1;
    for (i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];
        if (c >= '0' && c <= '9') {
            /* Digit: push its value (c - '0' turns '5' into 5). */
            push(&s, c - '0');
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            /* Operator: pop right operand first, then left operand. */
            int right = pop(&s);
            int left = pop(&s);
            int result = apply_op(c, left, right);
            printf("      %d %c %d = %d  (pushed back)\n", left, c, right, result);
            push(&s, result);
        }
    }
    return pop(&s);   /* the one number left is the answer */
}

int main(void) {
    /* Each postfix string and the infix it came from, for checking. */
    const char *tests[] = {"23*4+", "53+82-*", "82/3-"};
    const char *infix[] = {"2*3+4", "(5+3)*(8-2)", "8/2-3"};
    int i, count = 3;

    printf("=== 14 - Postfix Evaluation (Unit 2) ===\n\n");
    for (i = 0; i < count; i++) {
        printf("   Postfix: %-10s  (infix: %s)\n", tests[i], infix[i]);
        printf("   Steps:\n");
        int answer = evaluate_postfix(tests[i]);
        printf("   Answer: %d\n\n", answer);
    }

    printf("Check the first one by hand: 2 3 * 4 +\n"
           "  * Push 2, push 3. '*' pops 3 and 2 -> 2*3 = 6, push 6.\n"
           "  * Push 4. '+' pops 4 and 6 -> 6+4 = 10. Answer: 10.\n");
    return 0;
}
