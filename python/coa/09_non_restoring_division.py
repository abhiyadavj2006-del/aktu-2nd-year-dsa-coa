"""
09 - Non-Restoring Division (COA Unit 2)
==========================================
What is this?  Divide two unsigned binary numbers with the non-restoring
division algorithm - the faster cousin of restoring division (file 08).
Why it matters: AKTU Unit 2 - exams often ask you to compare restoring
and non-restoring division; this one saves a step on every wrong guess.
How it works: Same shift-left each step, but the operation depends on
the SIGN of A: if A is positive, subtract the divisor; if A is negative,
ADD the divisor instead. No restore step is ever needed - a wrong guess
is fixed by the next step's addition, and a final correction fixes the
remainder if it ends negative.
"""

# We use 4-bit numbers so the table stays readable.


def non_restoring_divide(dividend, divisor, bits=4):
    """Divide dividend by divisor, printing every step.
    Returns (quotient, remainder)."""
    print(f"  Dividend = {dividend} = {format(dividend, f'0{bits}b')}, "
          f"Divisor = {divisor} = {format(divisor, f'0{bits}b')}")
    remainder = 0                        # A register, starts at 0
    quotient = dividend                  # Q register, starts as dividend
    print(f"  {'Step':<6}{'Action':<36}{'A (rem)':<10}{'Q':<6}")
    print(f"  {'start':<6}{'':<36}{remainder:<10}{format(quotient, f'0{bits}b'):<6}")
    for step in range(1, bits + 1):
        # Step 1: shift A and Q left together by one bit.
        remainder = (remainder << 1) | (quotient >> (bits - 1))
        quotient = (quotient << 1) & ((1 << bits) - 1)
        # Step 2: the operation depends on the sign of A BEFORE the step.
        # Positive A -> subtract; negative A -> add (fixes the last guess).
        if remainder >= 0:
            remainder = remainder - divisor
            action = "A >= 0: A = A - divisor"
        else:
            remainder = remainder + divisor
            action = "A < 0: A = A + divisor"
        # Step 3: quotient bit is 1 if A stayed positive, else 0.
        if remainder >= 0:
            quotient = quotient | 1
            action += ", Q0 = 1"
        else:
            action += ", Q0 = 0"
        print(f"  {step:<6}{action:<36}{remainder:<10}{format(quotient, f'0{bits}b'):<6}")
    # Final step: if A ended negative, one last add fixes the remainder.
    if remainder < 0:
        remainder = remainder + divisor
        print(f"  {'final':<6}{'A < 0: add divisor back':<36}"
              f"{remainder:<10}{format(quotient, f'0{bits}b'):<6}")
    return quotient, remainder


def show(dividend, divisor):
    """Divide one pair and check the answer."""
    print(f"\n{dividend} / {divisor}:")
    quotient, remainder = non_restoring_divide(dividend, divisor)
    print(f"  Quotient = {quotient}, Remainder = {remainder}   "
          f"(check: {divisor} x {quotient} + {remainder} = "
          f"{divisor * quotient + remainder})")


if __name__ == "__main__":
    print("=== Non-Restoring Division (COA Unit 2) ===\n")
    print("Each step: shift left, then subtract if A is positive, ADD if")
    print("A is negative. No restore step - a wrong guess is fixed by")
    print("the next step instead of being undone straight away.\n")
    show(11, 3)      # 11 / 3 = 3 remainder 2
    show(14, 4)      # 14 / 4 = 3 remainder 2
    show(9, 2)       # 9 / 2 = 4 remainder 1
    print("\nKey idea: compare with file 08 - same answers, but no restore")
    print("steps, so non-restoring division is faster in hardware.")
