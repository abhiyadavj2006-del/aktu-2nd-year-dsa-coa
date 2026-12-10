"""
11 - ALU Simulation (COA Unit 2)
==================================
What is this?  A simple 8-bit ALU (Arithmetic Logic Unit) - the part of
the CPU that does AND, OR, XOR, NOT, ADD, SUB and shifts.
Why it matters: AKTU Unit 2 - the ALU is the heart of the processor;
every arithmetic and logic instruction ends up here.
How it works: Two 8-bit inputs A and B go in, a control code picks the
operation, and one 8-bit result (plus flags: zero, carry, sign) comes out.
Everything is kept to 8 bits with & 0xFF, like real hardware.
"""

# Operation codes: the control unit sends one of these to the ALU.
OPS = {"AND": 0, "OR": 1, "XOR": 2, "NOT": 3,
       "ADD": 4, "SUB": 5, "SHL": 6, "SHR": 7}


def alu(op, a, b=0):
    """Run one ALU operation on 8-bit operands a and b.

    Returns (result, flags) where flags is a small dictionary:
    Z = 1 if the result is zero, C = carry-out, N = sign bit (1 = negative).
    """
    a = a & 0xFF      # keep only the lowest 8 bits
    b = b & 0xFF
    carry = 0
    if op == "AND":
        result = a & b
    elif op == "OR":
        result = a | b
    elif op == "XOR":
        result = a ^ b
    elif op == "NOT":
        result = (~a) & 0xFF          # NOT uses only A; B is ignored
    elif op == "ADD":
        total = a + b
        result = total & 0xFF
        carry = 1 if total > 0xFF else 0
    elif op == "SUB":
        result = (a - b) & 0xFF
        carry = 1 if a < b else 0      # borrow: 1 if A was smaller than B
    elif op == "SHL":
        result = (a << 1) & 0xFF       # shift left = multiply by 2
        carry = (a >> 7) & 1           # the bit that fell off the left end
    elif op == "SHR":
        result = a >> 1                # shift right = divide by 2
        carry = a & 1                  # the bit that fell off the right end
    else:
        raise ValueError(f"Unknown ALU operation: {op}")
    flags = {"Z": 1 if result == 0 else 0,
             "C": carry,
             "N": (result >> 7) & 1}
    return result, flags


def show(op, a, b=0):
    """Run one operation and print it in decimal and binary."""
    result, flags = alu(op, a, b)
    if op == "NOT":
        print(f"  {op:<4} {a:>3} ({format(a, '08b')}) -> "
              f"{result:>3} ({format(result, '08b')})  flags {flags}")
    elif op in ("SHL", "SHR"):
        print(f"  {op:<4} {a:>3} ({format(a, '08b')}) -> "
              f"{result:>3} ({format(result, '08b')})  flags {flags}")
    else:
        print(f"  {a:>3} {op:<4} {b:>3}  ({format(a, '08b')} {op} {format(b, '08b')}) -> "
              f"{result:>3} ({format(result, '08b')})  flags {flags}")


if __name__ == "__main__":
    print("=== Simple 8-bit ALU (COA Unit 2) ===\n")
    print("Flags: Z = result is zero, C = carry/borrow, N = sign bit (1 = negative)\n")
    a, b = 0b10110011, 0b11001100      # A = 179, B = 204
    print(f"A = {a} ({format(a, '08b')}), B = {b} ({format(b, '08b')})\n")
    show("AND", a, b)
    show("OR", a, b)
    show("XOR", a, b)
    show("NOT", a)
    show("ADD", 100, 60)
    show("ADD", 200, 100)            # carry-out: 300 does not fit in 8 bits
    show("SUB", 100, 60)
    show("SUB", 60, 100)             # borrow: result wraps around
    show("SHL", 0b00001111)
    show("SHR", 0b11110000)
    print("\nKey idea: the control unit picks ONE operation with a code,")
    print("the ALU does it in one step, and the flags tell the CPU what")
    print("happened - a zero result or a carry changes the next decision.")
