"""
07 - Array Multiplier (COA Unit 2)
====================================
What is this?  Multiply two unsigned binary numbers with an array
multiplier - a grid of AND gates and adders that does the whole
multiplication in hardware, all at once.
Why it matters: AKTU Unit 2 - the array multiplier is the hardware
version of the multiplication you learned in school, and it shows how
combinational circuits (no clock, no steps) can multiply.
How it works: Each bit of A AND each bit of B makes a partial product
(a row of 0s and 1s). Then add the rows together, each row shifted one
place left - exactly like long multiplication on paper.
"""

# We use 4-bit numbers so the grid fits on screen.


def array_multiply(a, b, bits=4):
    """Multiply two unsigned numbers, showing the partial-product grid
    and the running total after each row is added."""
    a_bits = format(a, f"0{bits}b")
    b_bits = format(b, f"0{bits}b")
    print(f"  A = {a} = {a_bits}      B = {b} = {b_bits}")
    print("  Partial products (each row = A AND one bit of B, shifted):")
    total = 0
    # Read B from right to left: the rightmost bit is worth 1, next 2, etc.
    for i in range(bits - 1, -1, -1):
        bit_b = int(b_bits[i])
        shift = bits - 1 - i            # how far left this row is shifted
        row_value = a * bit_b * (2 ** shift)
        # The row as a bit string, for the picture.
        row_bits = format(a * bit_b, f"0{bits}b") + "0" * shift
        total += row_value
        print(f"    B bit {bit_b} (worth {2 ** shift}): "
              f"A AND {bit_b} = {row_bits}  ->  +{row_value}  (running total {total})")
    return total


def show(a, b):
    """Multiply one pair and check the answer."""
    print(f"\n{a} x {b}:")
    result = array_multiply(a, b)
    expected = a * b
    print(f"  Result: {result} = {format(result, '08b')}   "
          f"(expected {expected})   Correct: {result == expected}")


if __name__ == "__main__":
    print("=== Array Multiplier - Unsigned Binary (COA Unit 2) ===\n")
    print("Same idea as long multiplication on paper: make one row per")
    print("bit of B (A AND that bit), shift each row left, add all rows.\n")
    show(5, 3)       # 0101 x 0011 = 15
    show(11, 6)      # 1011 x 0110 = 66
    show(15, 15)     # biggest 4-bit x 4-bit = 225
    print("\nKey idea: in hardware every AND gate works at the same time,")
    print("so the array multiplier is fast - but it needs a lot of gates,")
    print("one AND gate and adder for every pair of bits.")
