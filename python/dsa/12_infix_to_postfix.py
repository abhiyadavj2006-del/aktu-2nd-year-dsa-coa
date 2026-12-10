"""
12 - Infix to Postfix Conversion (AKTU KCS-301 / BCS-301, Unit 2: Stacks)
------------------------------------------------------------------------------
WHAT:  Convert an expression like (A+B)*C into postfix form AB+C* using
       a stack. (Postfix = operators come AFTER their operands.)
WHY IT MATTERS: Computers evaluate postfix easily (no brackets, no
       precedence rules to remember), so this conversion is a classic
       exam question - and file 14 uses its output.
HOW IT WORKS: Scan left to right. Operands go straight to the output.
       Operators wait on a stack: an operator is pushed only after
       popping off any operator of HIGHER or EQUAL precedence (because
       those must happen first). '(' is pushed to mark a bracket;
       ')' pops everything until the matching '('.
"""

# Precedence: higher number = binds tighter = happens first.
PRECEDENCE = {"+": 1, "-": 1, "*": 2, "/": 2, "^": 3}


def infix_to_postfix(expression):
    """Convert an infix expression to postfix. Time: O(n)."""
    stack = []                     # holds operators and '('
    output = []                    # the postfix result, built up piece by piece
    for char in expression:
        if char.isalnum():         # operand (letter or digit): output at once
            output.append(char)
        elif char == "(":
            stack.append(char)     # remember the bracket for later
        elif char == ")":
            # Pop until the matching '(' - those operators belong inside.
            while stack and stack[-1] != "(":
                output.append(stack.pop())
            stack.pop()            # discard the '(' itself
        else:                      # an operator (+, -, *, /, ^)
            # Pop operators that must happen BEFORE this one.
            while (stack and stack[-1] != "("
                   and PRECEDENCE.get(stack[-1], 0) >= PRECEDENCE[char]):
                output.append(stack.pop())
            stack.append(char)
    # Anything still on the stack comes out last.
    while stack:
        output.append(stack.pop())
    return "".join(output)


if __name__ == "__main__":
    print("=== Infix to Postfix Conversion ===")
    examples = [
        "A+B*C",          # * binds tighter than +
        "(A+B)*C",        # brackets force A+B first
        "A+B*(C-D)",      # nested brackets
        "A^B^C",          # same precedence, left to right here
        "A*(B+C)/D",      # mixed operators
    ]
    for expr in examples:
        print(f"  Infix: {expr:<12} -> Postfix: {infix_to_postfix(expr)}")

    print("\nStep-by-step for (A+B)*C:")
    print("  A -> output 'A';  '(' pushed;  B -> output 'AB';")
    print("  '+' pushed;  ')' pops '+' -> 'AB+';  '*' pushed;")
    print("  C -> output 'AB+C';  end: pop '*' -> 'AB+C*'")
