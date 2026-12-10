"""
13 - Infix to Prefix Conversion (AKTU KCS-301 / BCS-301, Unit 2: Stacks)
------------------------------------------------------------------------------
WHAT:  Convert an expression like (A+B)*C into prefix form *+ABC using
       a stack. (Prefix = operators come BEFORE their operands.)
WHY IT MATTERS: Prefix is the mirror image of postfix - another classic
       exam question. Together with file 12 it completes the three
       notations: infix, postfix, prefix.
HOW IT WORKS: A neat trick - reverse the expression, swap '(' with ')',
       convert it to POSTFIX (exactly like file 12), then reverse the
       answer. Reversing turns prefix into postfix, so the same stack
       algorithm does the work.
"""

# This file reuses the postfix logic from file 12. If that is new,
# read 12 first - the only new idea here is the reverse-swap-reverse trick.


def infix_to_postfix(expression):
    """Same conversion as file 12: infix -> postfix. Time: O(n)."""
    precedence = {"+": 1, "-": 1, "*": 2, "/": 2, "^": 3}
    stack = []
    output = []
    for char in expression:
        if char.isalnum():
            output.append(char)
        elif char == "(":
            stack.append(char)
        elif char == ")":
            while stack and stack[-1] != "(":
                output.append(stack.pop())
            stack.pop()
        else:
            while (stack and stack[-1] != "("
                   and precedence.get(stack[-1], 0) >= precedence[char]):
                output.append(stack.pop())
            stack.append(char)
    while stack:
        output.append(stack.pop())
    return "".join(output)


def infix_to_prefix(expression):
    """Convert infix to prefix in three steps. Time: O(n)."""
    # Step 1: reverse the expression, swapping the brackets as we go.
    reversed_expr = []
    for char in reversed(expression):
        if char == "(":
            reversed_expr.append(")")
        elif char == ")":
            reversed_expr.append("(")
        else:
            reversed_expr.append(char)
    # Step 2: convert the reversed expression to postfix.
    postfix = infix_to_postfix("".join(reversed_expr))
    # Step 3: reverse the postfix result - that is the prefix form.
    return postfix[::-1]


if __name__ == "__main__":
    print("=== Infix to Prefix Conversion ===")
    examples = [
        "A+B*C",
        "(A+B)*C",
        "A+B*(C-D)",
        "A*(B+C)/D",
    ]
    for expr in examples:
        print(f"  Infix: {expr:<12} -> Prefix: {infix_to_prefix(expr)}")

    print("\nStep-by-step for (A+B)*C:")
    print("  Reverse + swap brackets: )C*(B+A(")
    print("  Postfix of that:         C B A + *  ->  'CBA+*'")
    print("  Reverse the result:      '*+ABC'")
