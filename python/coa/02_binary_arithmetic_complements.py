"""
02 - Binary Arithmetic and Complements (COA Unit 1)
=====================================================
What is this?  1's complement, 2's complement, and signed addition /
subtraction in binary - the way computers actually store negative numbers.
Why it matters: AKTU Unit 1 - computers cannot store a minus sign, so they
store negatives as 2's complement. Every ALU addition uses this idea.
How it works: 1's complement flips every bit; 2's complement flips bits
then adds 1. Subtraction A - B is done as A + (2's complement of B).
"""

# How many bits we use. 8 bits can hold -128 to +127 in 2's complement.
BITS = 8


def to_binary(value, bits=BITS):
    """Write a value as a binary string of exactly `bits` bits."""
    return format(value & ((1 << bits) - 1), f"0{bits}b")


def ones_complement(bits_str):
    """1's complement: flip every bit (0 -> 1, 1 -> 0)."""
    return "".join("1" if ch == "0" else "0" for ch in bits_str)


def twos_complement(bits_str):
    """2's complement: flip every bit, then add 1. This is how -x is stored."""
    flipped = ones_complement(bits_str)
    value = int(flipped, 2) + 1
    return to_binary(value)


def to_signed(bits_str):
    """Read an 8-bit pattern back as a signed decimal number."""
    value = int(bits_str, 2)
    if bits_str[0] == "1":          # top bit 1 means the number is negative
        value = value - (1 << len(bits_str))
    return value


def add_signed(a, b):
    """Add two signed numbers the way hardware does: add the bit patterns,
    keep only 8 bits, and report if the result overflowed (did not fit)."""
    result_bits = to_binary(a + b)
    result = to_signed(result_bits)
    # Overflow: two positives gave a negative, or two negatives gave positive.
    overflow = (a >= 0 and b >= 0 and result < 0) or \
               (a < 0 and b < 0 and result >= 0)
    return result_bits, result, overflow


def show_number(n):
    """Show one number in binary, its 1's and 2's complement."""
    bits_str = to_binary(n)
    print(f"  {n:>4}  -> binary {bits_str} | "
          f"1's comp {ones_complement(bits_str)} | "
          f"2's comp {twos_complement(bits_str)} "
          f"(= {to_signed(twos_complement(bits_str))})")


def show_add(a, b):
    """Show one addition with its bit pattern and overflow flag."""
    bits_str, result, overflow = add_signed(a, b)
    print(f"  {a} + ({b}) = {result}   bits: {bits_str}   overflow: {overflow}")


def show_sub(a, b):
    """Show subtraction done as addition of the 2's complement: A - B = A + (-B)."""
    neg_b_bits = twos_complement(to_binary(b))
    bits_str, result, overflow = add_signed(a, to_signed(neg_b_bits))
    print(f"  {a} - {b} = {a} + ({to_signed(neg_b_bits)}) = {result}   "
          f"bits: {bits_str}   overflow: {overflow}")


if __name__ == "__main__":
    print("=== 1's / 2's Complement and Signed Arithmetic (COA Unit 1) ===\n")
    print("Positive and negative numbers in 8-bit 2's complement:")
    for n in [5, -5, 13, -13, 0, 127, -128]:
        show_number(n)
    print("\nSigned addition (hardware adds bit patterns, top bit = sign):")
    show_add(25, 17)
    show_add(25, -17)
    show_add(-25, -17)
    show_add(100, 50)      # overflow: 150 does not fit in 8-bit signed range
    print("\nSubtraction as addition of the 2's complement:")
    show_sub(25, 17)
    show_sub(10, 25)
    print("\nKey idea: -x is stored as (2's complement of x), so the adder")
    print("never needs a separate subtractor circuit.")
