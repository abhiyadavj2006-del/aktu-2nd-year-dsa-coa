"""
05 - Carry Lookahead Adder (COA Unit 2)
=========================================
What is this?  Adds two binary numbers two ways - ripple-carry (slow,
one bit at a time) and carry-lookahead (fast, all carries at once) - and
counts the steps each one takes.
Why it matters: AKTU Unit 2 - the adder is the heart of the ALU, and the
carry-lookahead adder is the classic exam question on speeding it up.
How it works: For each bit, generate G = A AND B (this bit creates a
carry) and propagate P = A XOR B (this bit passes a carry along). Ripple
waits for each carry; lookahead computes every carry from G and P at once.
"""

# We add 4-bit numbers here so the tables stay small and readable.


def ripple_carry_add(a, b, bits=4):
    """Ripple-carry addition: bit 0 first, its carry ripples to bit 1,
    then bit 2, then bit 3 - one step per bit, so 4 steps for 4 bits."""
    a_bits = format(a, f"0{bits}b")   # e.g. 11 -> "1011"
    b_bits = format(b, f"0{bits}b")
    carry = 0
    result_bits = []
    steps = 0
    print("  Ripple-carry (waits for each carry):")
    # Work from the rightmost bit (least significant) to the left.
    for i in range(bits - 1, -1, -1):
        bit_a = int(a_bits[i])
        bit_b = int(b_bits[i])
        total = bit_a + bit_b + carry
        result_bits.append(str(total % 2))   # sum bit
        carry = total // 2                   # carry to the next bit
        steps += 1
        print(f"    bit {bits - 1 - i}: {bit_a} + {bit_b} + carry-in {total - bit_a - bit_b}"
              f" -> sum {total % 2}, carry-out {carry}")
    result_bits.reverse()
    return int("".join(result_bits), 2), carry, steps


def carry_lookahead_add(a, b, bits=4):
    """Carry-lookahead addition: first compute G and P for ALL bits,
    then work out every carry in one go from the formula
    C(i+1) = G(i) OR (P(i) AND C(i)). Only 2 levels of logic, not 4 steps."""
    a_bits = format(a, f"0{bits}b")
    b_bits = format(b, f"0{bits}b")
    # Step 1: G and P for every bit (all at once, in parallel).
    g = []   # generate: this bit creates a carry all by itself
    p = []   # propagate: this bit passes an incoming carry forward
    for i in range(bits):
        bit_a = int(a_bits[i])
        bit_b = int(b_bits[i])
        g.append(bit_a & bit_b)
        p.append(bit_a ^ bit_b)
    print(f"  Generate G = A AND B : {g}   (left to right, bit 3..bit 0)")
    print(f"  Propagate P = A XOR B: {p}")
    # Step 2: every carry from G, P and the starting carry C0 = 0.
    # C1 = G0 + P0*C0, C2 = G1 + P1*G0 + P1*P0*C0, and so on.
    carries = [0]                       # C0 = 0 (no carry into bit 0)
    for i in range(bits):
        # i = 0 is the rightmost bit; G/P lists are left-to-right, so index
        # from the right end.
        gi = g[bits - 1 - i]
        pi = p[bits - 1 - i]
        carries.append(gi or (pi and carries[i]))
    print(f"  Carries C0..C{bits} (all computed at once): {carries}")
    # Step 3: sum bits are simply P XOR carry-in, for every bit at once.
    result_bits = []
    for i in range(bits):
        pi = p[i]
        carry_in = carries[bits - 1 - i]
        result_bits.append(str(pi ^ carry_in))
    return int("".join(result_bits), 2), carries[-1], 2   # 2 logic levels


def show(a, b):
    """Add one pair of numbers both ways and compare the step counts."""
    print(f"\nAdding {a} ({format(a, '04b')}) + {b} ({format(b, '04b')}):")
    r_sum, r_carry, r_steps = ripple_carry_add(a, b)
    print(f"    Ripple result: {r_sum} (carry-out {r_carry}) in {r_steps} steps")
    c_sum, c_carry, c_steps = carry_lookahead_add(a, b)
    print(f"    Lookahead result: {c_sum} (carry-out {c_carry}) "
          f"in {c_steps} logic levels")
    print(f"    Same answer: {r_sum == c_sum and r_carry == c_carry} | "
          f"speed-up: {r_steps} steps -> {c_steps} levels")


if __name__ == "__main__":
    print("=== Ripple-Carry vs Carry-Lookahead Adder (COA Unit 2) ===\n")
    show(11, 6)    # 1011 + 0110 = 10001 (17, carry-out 1)
    show(7, 5)     # 0111 + 0101 = 1100 (12, no carry-out)
    print("\nKey idea: ripple waits - each bit waits for the carry before it,")
    print("so time grows with the number of bits. Lookahead computes all")
    print("carries from G and P in parallel, so time stays almost flat.")
