/*
 * 12 - Infix to Postfix Conversion (Using a Stack)
 * -------------------------------------------------
 * What is this?  Converts normal maths notation, like A+B*C,
 * (called INFIX -- the operator sits BETWEEN its operands) into
 * POSTFIX, like ABC*+ (operator sits AFTER its operands).
 * Computers prefer postfix: it needs no brackets and can be
 * evaluated with a single stack (see file 14).
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Stacks,
 * Applications). A very common exam question, often with a
 * step-by-step trace.
 * How it works: scan left to right. Operands (letters/digits) go
 * straight to the output. Operators go onto a stack, but first
 * pop out any operator on the stack with HIGHER or EQUAL
 * precedence (+,- are 1; *,/ are 2; ^ is 3). '(' is pushed and
 * waits; ')' pops everything until '(' is found.
 *
 * Time complexity: O(n) -- each character is pushed/popped once.
 * Only standard library headers are used. Demo expression is fixed.
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

/* A tiny character stack, just for this program. */
typedef struct {
    char arr[MAX];
    int top;
} CharStack;

void push(CharStack *s, char c) {
    if (s->top < MAX - 1) {
        s->arr[++(s->top)] = c;
    }
}

char pop(CharStack *s) {
    if (s->top == -1) {
        return '\0';
    }
    return s->arr[(s->top)--];
}

char peek(CharStack *s) {
    if (s->top == -1) {
        return '\0';
    }
    return s->arr[s->top];
}

/* Precedence: higher number = binds tighter. */
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

int is_operator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* Convert infix (in `infix`) to postfix (written into `postfix`). */
void infix_to_postfix(const char *infix, char *postfix) {
    CharStack s;
    int i, j = 0;
    s.top = -1;

    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9')) {
            /* Operand: write it straight to the output. */
            postfix[j++] = c;
        } else if (c == '(') {
            /* Opening bracket: push it and wait for its ')'. */
            push(&s, c);
        } else if (c == ')') {
            /* Closing bracket: pop until the matching '('. */
            while (peek(&s) != '\0' && peek(&s) != '(') {
                postfix[j++] = pop(&s);
            }
            pop(&s);   /* throw away the '(' itself */
        } else if (is_operator(c)) {
            /* Operator: pop out anything with higher or equal
               precedence first (it must be applied first). */
            while (peek(&s) != '\0' && peek(&s) != '(' &&
                   precedence(peek(&s)) >= precedence(c)) {
                postfix[j++] = pop(&s);
            }
            push(&s, c);
        }
        /* Spaces and anything else are simply ignored. */
    }
    /* Pop whatever operators are still on the stack. */
    while (s.top != -1) {
        postfix[j++] = pop(&s);
    }
    postfix[j] = '\0';
}

int main(void) {
    /* Fixed demo expressions, simple first, then harder. */
    const char *tests[] = {"A+B*C", "(A+B)*C", "A+B*C-D/E", "A*(B+C)/D"};
    char postfix[MAX];
    int i, count = 4;

    printf("=== 12 - Infix to Postfix (Unit 2) ===\n\n");
    for (i = 0; i < count; i++) {
        infix_to_postfix(tests[i], postfix);
        printf("   Infix:   %-12s -> Postfix: %s\n", tests[i], postfix);
    }

    printf("\nCheck the first one by hand: A+B*C\n"
           "  * A goes to output. '+' goes on the stack.\n"
           "  * B goes to output. '*' has higher precedence than\n"
           "    '+', so it goes on the stack too.\n"
           "  * C goes to output. End of input: pop '*' then '+'.\n"
           "  * Result: ABC*+ -- exactly what the program printed.\n");
    return 0;
}
