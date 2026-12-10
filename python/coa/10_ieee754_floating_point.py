"""
10 - IEEE 754 Floating-Point (COA Unit 2)
===========================================
What is this?  Encode and decode IEEE 754 single-precision (32-bit)
floating-point numbers - the format every computer uses for decimals.
Why it matters: AKTU Unit 2 - floating-point representation is a core
exam topic; this is how 3.14, -0.5, etc. are actually stored in memory.
How it works: 32 bits = 1 sign bit + 8 exponent bits + 23 mantissa bits.
The value is (-1)^sign x (1.mantissa) x 2^(exponent - 127). The 127 is
called the bias, and the leading 1 of the mantissa is hidden (implied).
"""

# The struct module is part of Python's standard library - it packs a
# float into exactly the 4 bytes IEEE 754 uses.
import struct


def encode(value):
    """Turn a Python float into its 32-bit IEEE 754 pattern.

    Returns a dictionary with the sign, exponent and mantissa parts
    spelled out, plus the full 32-bit string.
    """
    packed = struct.pack(">f", value)     # ">f" = big-endian 32-bit float
    bits = format(int.from_bytes(packed, "big"), "032b")
    sign = int(bits[0])                   # bit 31: 0 = positive, 1 = negative
    exponent_bits = bits[1:9]             # bits 30..23
    mantissa_bits = bits[9:]              # bits 22..0
    exponent = int(exponent_bits, 2)      # stored exponent (with bias 127)
    return {
        "bits": bits,
        "sign": sign,
        "exponent_bits": exponent_bits,
        "exponent": exponent,
        "true_exponent": exponent - 127,  # remove the bias to get the real power
        "mantissa_bits": mantissa_bits,
    }


def decode(bits):
    """Turn a 32-bit string back into a float, showing the formula used."""
    sign = int(bits[0])
    exponent = int(bits[1:9], 2)
    mantissa_bits = bits[9:]
    if exponent == 0 and int(mantissa_bits, 2) == 0:
        return 0.0 if sign == 0 else -0.0
    # Mantissa: 1 + first bit/2 + second bit/4 + ... (the leading 1 is hidden)
    mantissa = 1.0
    for i, ch in enumerate(mantissa_bits):
        if ch == "1":
            mantissa += 2 ** (-(i + 1))
    value = ((-1) ** sign) * mantissa * (2 ** (exponent - 127))
    return value


def show(value):
    """Encode one number and decode it back, printing every field."""
    parts = encode(value)
    print(f"  Value: {value}")
    print(f"    32 bits : {parts['bits']}")
    print(f"    Sign    : {parts['sign']}  ({'negative' if parts['sign'] else 'positive'})")
    print(f"    Exponent: {parts['exponent_bits']} = {parts['exponent']} "
          f"(bias 127 -> true exponent {parts['true_exponent']})")
    print(f"    Mantissa: {parts['mantissa_bits']}  (hidden 1. in front)")
    print(f"    Formula : (-1)^{parts['sign']} x 1.{parts['mantissa_bits'][:8]}... "
          f"x 2^{parts['true_exponent']}")
    print(f"    Decoded back: {decode(parts['bits'])}")


if __name__ == "__main__":
    print("=== IEEE 754 Single-Precision Floating Point (COA Unit 2) ===\n")
    print("Layout: [sign 1 bit][exponent 8 bits][mantissa 23 bits]")
    print("Value = (-1)^sign x (1.mantissa) x 2^(exponent - 127)\n")
    show(3.14)
    show(-0.5)
    show(1.0)
    show(255.0)
    print("\nKey idea: the exponent is stored with a bias of 127 so that")
    print("small and large numbers both fit, and the leading 1 of the")
    print("mantissa is not stored - it is always there, so it is free.")
