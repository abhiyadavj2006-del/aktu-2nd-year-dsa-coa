/* ============================================================================
 * 11_alu_simulation.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  A simple 8-bit ALU (Arithmetic Logic Unit) - the part of the CPU
 *        that actually computes. It does AND, OR, XOR, NOT, ADD, SUB and
 *        shifts on two 8-bit numbers.
 * WHY IT MATTERS: The ALU is where every calculation happens. Exams ask
 *        what the ALU does for each operation code, and how flags like
 *        Zero and Carry are set. This shows both.
 * HOW IT WORKS: A small function takes an operation code (0-7) and two
 *        operands, does the operation with plain C operators, and sets
 *        two flags: Zero (result is 0) and Carry (addition overflowed).
 *        The demo runs every operation on the same two numbers, A and B.
 * ========================================================================== */
#include <stdio.h>
#include <stdint.h>

#define OP_AND 0
#define OP_OR  1
#define OP_XOR 2
#define OP_NOT 3
#define OP_ADD 4
#define OP_SUB 5
#define OP_SHL 6   /* shift left  by 1 */
#define OP_SHR 7   /* shift right by 1 (logical) */

/* Print an 8-bit value as binary. */
void print_bin(uint8_t v) {
    int i;
    for (i = 7; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0');
}

/* One ALU operation. Sets *zero and *carry flags, returns the 8-bit result. */
uint8_t alu(int op, uint8_t a, uint8_t b, int *zero, int *carry) {
    uint8_t result = 0;
    *carry = 0;
    switch (op) {
        case OP_AND: result = a & b; break;
        case OP_OR:  result = a | b; break;
        case OP_XOR: result = a ^ b; break;
        case OP_NOT: result = (uint8_t)~a; break;   /* NOT uses only A */
        case OP_ADD: {
            int full = a + b;            /* use int so we can see the carry */
            result = (uint8_t)full;
            *carry = (full > 255) ? 1 : 0;
            break;
        }
        case OP_SUB: {
            int full = a - b;
            result = (uint8_t)full;
            *carry = (full < 0) ? 1 : 0; /* borrow, shown as carry = 1 */
            break;
        }
        case OP_SHL: *carry = (a >> 7) & 1; result = (uint8_t)(a << 1); break;
        case OP_SHR: *carry = a & 1;        result = (uint8_t)(a >> 1); break;
        default: result = 0; break;
    }
    *zero = (result == 0) ? 1 : 0;
    return result;
}

int main(void) {
    uint8_t A = 0x3C;   /* 00111100 = 60 */
    uint8_t B = 0x0F;   /* 00001111 = 15 */
    /* The operation names, in the same order as the codes 0-7 above. */
    const char *names[] = {"AND", "OR ", "XOR", "NOT", "ADD", "SUB", "SHL", "SHR"};
    int op, zero, carry;
    uint8_t result;

    printf("=== Simple 8-bit ALU (Unit 2) ===\n\n");
    printf("A = "); print_bin(A); printf(" (%d)\n", A);
    printf("B = "); print_bin(B); printf(" (%d)\n\n", B);
    printf("Op   | Result   | Dec | Zero | Carry\n");
    printf("-----+----------+-----+------+------\n");
    for (op = 0; op < 8; op++) {
        result = alu(op, A, B, &zero, &carry);
        printf("%s  | ", names[op]);
        print_bin(result);
        printf(" | %3d |  %d   |   %d\n", result, zero, carry);
    }
    printf("\nExamples to remember:\n");
    printf("  AND masks bits off (A AND 00001111 keeps only the low half).\n");
    printf("  ADD 60 + 15 = 75, no carry. SUB 60 - 15 = 45, no borrow.\n");
    printf("  SHL doubles the number, SHR halves it (60 -> 120, 60 -> 30).\n");
    printf("  Zero flag = 1 only when the result is exactly 0.\n");
    return 0;
}
