"""
01 - Number System Conversions (COA Unit 1)
================================================
What is this?  Convert numbers between decimal, binary, octal and
hexadecimal - including the fractional part after the point.
Why it matters: AKTU Unit 1 starts with number systems; almost every
COA exam asks for a conversion, and computers store everything in binary.
How it works: Integer part - keep dividing by the new base and collect
remainders. Fractional part - keep multiplying by the new base and collect
the whole-number part. The code below does both, step by step.
"""

# We only need the standard library - nothing to install.
DIGITS = "0123456789ABCDEF"


def decimal_to_base(number, base, frac_digits=6):
    """Convert a decimal number (e.g. 25.625) to the given base (2, 8 or 16).

    Steps: (1) split into integer + fraction, (2) integer: repeated division,
    (3) fraction: repeated multiplication. Returns the result as a string.
    """
    integer_part = int(number)                 # part before the point
    fraction_part = number - integer_part      # part after the point

    # --- Integer part: divide again and again, remainders are the answer ---
    if integer_part == 0:
        int_result = "0"
    else:
        remainders = []
        n = integer_part
        while n > 0:
            remainders.append(DIGITS[n % base])  # remainder = one digit
            n = n // base                        # shrink the number
        remainders.reverse()                     # first remainder is last digit
        int_result = "".join(remainders)

    # --- Fractional part: multiply again and again, whole part is a digit ---
    if fraction_part == 0:
        return int_result
    frac_result = []
    f = fraction_part
    for _ in range(frac_digits):
        f = f * base
        digit = int(f)                      # whole part becomes the next digit
        frac_result.append(DIGITS[digit])
        f = f - digit                       # keep only the leftover fraction
        if f == 0:
            break
    return int_result + "." + "".join(frac_result)


def base_to_decimal(text, base):
    """Convert a number written in the given base back to decimal.

    Steps: integer part - multiply each digit by base^position;
    fraction part - divide each digit by base^position.
    """
    if "." in text:
        int_text, frac_text = text.split(".")
    else:
        int_text, frac_text = text, ""

    # Integer part: leftmost digit has the biggest place value.
    value = 0
    for ch in int_text:
        value = value * base + DIGITS.index(ch.upper())

    # Fractional part: first digit after the point is worth 1/base, etc.
    place = 1.0 / base
    for ch in frac_text:
        value = value + DIGITS.index(ch.upper()) * place
        place = place / base
    return value


def show(number):
    """Print one decimal number in all four bases, and back again."""
    print(f"Decimal: {number}")
    for base, name in [(2, "Binary"), (8, "Octal"), (16, "Hexadecimal")]:
        converted = decimal_to_base(number, base)
        back = base_to_decimal(converted, base)
        print(f"  {name:<13}: {converted:<12}  (back to decimal: {back})")
    print()


if __name__ == "__main__":
    print("=== Number System Conversions (COA Unit 1) ===\n")
    # Simple whole numbers first, then numbers with a fraction.
    show(25)
    show(255)
    show(25.625)
    show(10.75)
    print("Remember: binary = base 2, octal = base 8, hex = base 16.")
    print("Hex uses A=10, B=11, C=12, D=13, E=14, F=15.")
