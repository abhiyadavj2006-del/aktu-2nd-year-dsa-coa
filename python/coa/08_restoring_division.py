"""
08 - Restoring Division (COA Unit 2)
======================================
What is this?  Divide two unsigned binary numbers with the restoring
division algorithm - the simple, easy-to-follow method.
Why it matters: AKTU Unit 2 - division is the hardest of the four
operations in hardware; restoring division is the first method the
syllabus teaches, and exams ask for its step table.
How it works: Repeat: shift the remainder and quotient left, subtract
the divisor. If the result went negative, the subtraction was wrong -
RESTORE the old remainder (add the divisor back) and put 0 in the
quotient bit. Otherwise keep it and put 1 in the quotient bit.
"""

# We use 4-bit numbers so the table stays readable.


def restoring_divide(dividend, divisor, bits=4):
    """Divide dividend by divisor, printing every step.
    Returns (quotient, remainder)."""
    print(f"  Dividend = {dividend} = {format(dividend, f'0{bits}b')}, "
          f"Divisor = {divisor} = {format(divisor, f'0{bits}b')}")
    remainder = 0                        # A register, starts at 0
    quotient = dividend                  # Q register, starts as dividend
    print(f"  {'Step':<6}{'Action':<34}{'A (rem)':<10}{'Q':<6}")
    print(f"  {'start':<6}{'':<34}{remainder:<10}{format(quotient, f'0{bits}b'):<6}")
    for step in range(1, bits + 1):
        # Step 1: shift A and Q left together by one bit.
        # The top bit of Q moves into A; a 0 enters at the bottom of Q.
        remainder = (remainder << 1) | (quotient >> (bits - 1))
        quotient = (quotient << 1) & ((1 << bits) - 1)
        # Step 2: try subtracting the divisor: A = A - divisor.
        remainder = remainder - divisor
        if remainder < 0:
            # Went negative: restore A (add divisor back) and set Q0 = 0.
            remainder = remainder + divisor
            action = "A < 0: restore, Q0 = 0"
        else:
            # Stayed positive: keep it and set Q0 = 1.
            quotient = quotient | 1
            action = "A >= 0: keep, Q0 = 1"
        print(f"  {step:<6}{action:<34}{remainder:<10}{format(quotient, f'0{bits}b'):<6}")
    return quotient, remainder


def show(dividend, divisor):
    """Divide one pair and check the answer."""
    print(f"\n{dividend} / {divisor}:")
    quotient, remainder = restoring_divide(dividend, divisor)
    print(f"  Quotient = {quotient}, Remainder = {remainder}   "
          f"(check: {divisor} x {quotient} + {remainder} = "
          f"{divisor * quotient + remainder})")


if __name__ == "__main__":
    print("=== Restoring Division (COA Unit 2) ===\n")
    print("Each step: shift left, subtract divisor. If A goes negative,")
    print("add the divisor back (restore) and record 0; else record 1.\n")
    show(11, 3)      # 11 / 3 = 3 remainder 2
    show(14, 4)      # 14 / 4 = 3 remainder 2
    show(9, 2)       # 9 / 2 = 4 remainder 1
    print("\nKey idea: 'restoring' means undoing a subtraction that went")
    print("too far. It is simple but wastes a step every time the guess")
    print("was wrong - that is what non-restoring division (file 09) fixes.")
