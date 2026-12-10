"""
06 - Booth's Multiplication Algorithm (COA Unit 2)
====================================================
What is this?  Multiply two signed binary numbers with Booth's algorithm
- the fast method that handles negative numbers and skips over long
runs of 1s instead of adding again and again.
Why it matters: AKTU Unit 2 - Booth's algorithm is a favourite exam
question; it is how real multipliers handle signed numbers efficiently.
How it works: Look at the lowest bit of the multiplier (Q0) and one extra
bit Q-1 next to it. 10 means subtract the multiplicand, 01 means add it,
00 or 11 means do nothing - then shift everything right and repeat.
"""

# We use 4-bit numbers so the table stays small enough to follow by hand.


def to_bits(value, bits=4):
    """Write a signed value as a two's-complement bit string."""
    return format(value & ((1 << bits) - 1), f"0{bits}b")


def to_signed(bits_str):
    """Read a bit string back as a signed decimal number."""
    value = int(bits_str, 2)
    if bits_str[0] == "1":      # top bit 1 = negative
        value -= (1 << len(bits_str))
    return value


def booths_multiply(multiplicand, multiplier, bits=4):
    """Multiply two signed numbers with Booth's algorithm, printing
    every step. A = accumulator (starts 0), Q = multiplier, Q-1 = extra bit."""
    m = to_bits(multiplicand, bits)     # multiplicand M
    a = "0" * bits                      # accumulator A, starts at zero
    q = to_bits(multiplier, bits)       # multiplier Q
    q_minus_1 = "0"                     # the extra bit Q-1, starts at zero
    print(f"  M (multiplicand) = {multiplicand} = {m}")
    print(f"  Start: A={a}  Q={q}  Q-1={q_minus_1}")
    print(f"  {'Step':<6}{'Q0 Q-1':<9}{'Action':<28}{'A':<7}{'Q':<7}Q-1")
    for step in range(1, bits + 1):
        pair = q[-1] + q_minus_1        # look at the last two bits
        if pair == "01":
            action = "A = A + M (add)"
            a = to_bits(to_signed(a) + multiplicand, bits)
        elif pair == "10":
            action = "A = A - M (subtract)"
            a = to_bits(to_signed(a) - multiplicand, bits)
        else:
            action = "No operation"
        # Arithmetic shift right: the sign bit of A is copied, A's last
        # bit falls into Q, and Q's last bit falls into Q-1.
        combined = a + q + q_minus_1
        shifted = combined[0] + combined[:-1]   # copy sign bit, shift right
        a, q, q_minus_1 = shifted[:bits], shifted[bits:2 * bits], shifted[-1]
        print(f"  {step:<6}{pair:<9}{action:<28}{a:<7}{q:<7}{q_minus_1}")
    result = to_signed(a + q)           # the answer is the pair A followed by Q
    return result


def show(multiplicand, multiplier):
    """Multiply one pair and check the answer against plain maths."""
    print(f"\n{multiplicand} x {multiplier}:")
    result = booths_multiply(multiplicand, multiplier)
    expected = multiplicand * multiplier
    print(f"  Result: {result}   (expected {expected})   Correct: {result == expected}")


if __name__ == "__main__":
    print("=== Booth's Multiplication Algorithm (COA Unit 2) ===\n")
    print("Rule each step: look at Q0 and Q-1 -> 01 add M, 10 subtract M,")
    print("00 or 11 do nothing; then shift A, Q and Q-1 right together.\n")
    show(3, 4)       # positive x positive
    show(-3, 4)      # negative x positive
    show(5, -2)      # positive x negative
    show(-4, -3)     # negative x negative
    print("\nKey idea: Booth's trick turns a run of 1s into one subtraction")
    print("and one addition, so fewer additions are needed than in the")
    print("schoolbook method - and negatives work with no special case.")
