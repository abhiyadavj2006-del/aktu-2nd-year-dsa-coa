/*
 * 13 - Infix to Prefix Conversion (Using a Stack)
 * ------------------------------------------------
 * What is this?  Converts normal maths notation (INFIX, like
 * A+B*C) into PREFIX, like +A*BC (operator sits BEFORE its
 * operands). Prefix is the mirror image of postfix (file 12).
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Stacks,
 * Applications). Often asked right after infix-to-postfix.
 * How it works: the trick is to REVERSE the infix string, swap
 * '(' with ')', run the SAME postfix algorithm (file 12), and
 * then REVERSE the result. Reversing turns prefix into postfix
 * and back again -- that is the whole trick.
 *   (Note: for '^' this simple reversal treats it as left-
 *   associative; that is the standard textbook simplification.)
 *
 * Time complexity: O(n).
 * Only standard library headers are used. Demo expressions are fixed.
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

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

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

int is_operator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* Reverse a string in place. */
void reverse_str(char *str) {
    int i, j;
    char temp;
    int len = (int)strlen(str);
    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

/* Same postfix conversion as file 12, kept here so this file
   is self-contained and can be read on its own.
   One important difference: when the input is a REVERSED infix
   string, equal-precedence operators must NOT be popped (strict
   '>' instead of '>='). Reversing flips left-to-right associativity,
   so popping on equal precedence would give the wrong answer for
   expressions like A+B-C. With '>', A+B*C-D/E converts correctly. */
void infix_to_postfix(const char *infix, char *postfix) {
    CharStack s;
    int i, j = 0;
    s.top = -1;
    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9')) {
            postfix[j++] = c;
        } else if (c == '(') {
            push(&s, c);
        } else if (c == ')') {
            while (peek(&s) != '\0' && peek(&s) != '(') {
                postfix[j++] = pop(&s);
            }
            pop(&s);
        } else if (is_operator(c)) {
            while (peek(&s) != '\0' && peek(&s) != '(' &&
                   precedence(peek(&s)) > precedence(c)) {
                postfix[j++] = pop(&s);
            }
            push(&s, c);
        }
    }
    while (s.top != -1) {
        postfix[j++] = pop(&s);
    }
    postfix[j] = '\0';
}

/* Infix -> prefix in three steps:
   1. Reverse the infix and swap ( with ).
   2. Convert that to postfix.
   3. Reverse the postfix -- that is the prefix. */
void infix_to_prefix(const char *infix, char *prefix) {
    char rev[MAX], post[MAX];
    int i;
    strcpy(rev, infix);
    reverse_str(rev);
    /* After reversing, every bracket faces the wrong way: fix them. */
    for (i = 0; rev[i] != '\0'; i++) {
        if (rev[i] == '(') {
            rev[i] = ')';
        } else if (rev[i] == ')') {
            rev[i] = '(';
        }
    }
    infix_to_postfix(rev, post);
    strcpy(prefix, post);
    reverse_str(prefix);
}

int main(void) {
    const char *tests[] = {"A+B*C", "(A+B)*C", "A+B*C-D/E", "A*(B+C)/D"};
    char prefix[MAX];
    int i, count = 4;

    printf("=== 13 - Infix to Prefix (Unit 2) ===\n\n");
    for (i = 0; i < count; i++) {
        infix_to_prefix(tests[i], prefix);
        printf("   Infix:   %-12s -> Prefix: %s\n", tests[i], prefix);
    }

    printf("\nCheck the first one: A+B*C\n"
           "  * Reverse: C*B+A.  Postfix of that: CB*A+\n"
           "  * Reverse again: +A*BC -- the prefix form.\n"
           "Compare with file 12: the same expression in postfix\n"
           "is ABC*+. Prefix is its mirror image.\n");
    return 0;
}
