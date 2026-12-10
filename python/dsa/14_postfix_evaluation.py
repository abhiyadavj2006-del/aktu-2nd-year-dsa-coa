"""
14 - Postfix Evaluation (AKTU KCS-301 / BCS-301, Unit 2: Stacks)
------------------------------------------------------------------------------
WHAT:  Evaluate a postfix expression like 2 3 + 5 * (meaning (2+3)*5)
       using a stack, and get the numeric answer.
WHY IT MATTERS: This is WHY postfix exists - evaluation needs no
       brackets and no precedence rules, just one simple stack pass.
       A very common exam question, and the payoff for files 12 and 13.
HOW IT WORKS: Scan left to right. Numbers are pushed onto the stack.
       When an operator appears, pop the top TWO numbers, apply the
       operator (first popped = right operand, second = left operand),
       and push the result back. At the end, one number remains: the
       answer.
"""

# Supported operators. '^' means power.


def evaluate_postfix(expression):
    """Evaluate a postfix expression. Tokens are separated by spaces.
    Time: O(n)."""
    stack = []
    for token in expression.split():
        if token.lstrip("-").isdigit():   # a number (possibly negative)
            stack.append(int(token))
        else:                             # an operator: use the top two numbers
            right = stack.pop()           # popped first = right operand
            left = stack.pop()            # popped second = left operand
            if token == "+":
                stack.append(left + right)
            elif token == "-":
                stack.append(left - right)
            elif token == "*":
                stack.append(left * right)
            elif token == "/":
                stack.append(left / right)
            elif token == "^":
                stack.append(left ** right)
            else:
                raise ValueError(f"Unknown operator: {token}")
    return stack.pop()                    # the last remaining number


if __name__ == "__main__":
    print("=== Postfix Evaluation ===")
    examples = [
        ("2 3 + 5 *",    "(2 + 3) * 5"),
        ("2 3 4 * +",    "2 + (3 * 4)"),
        ("5 2 - 3 *",    "(5 - 2) * 3"),
        ("8 2 / 2 +",    "(8 / 2) + 2"),
        ("2 3 ^ 4 +",    "(2^3) + 4"),
    ]
    for expr, meaning in examples:
        print(f"  Postfix: {expr:<14} = {evaluate_postfix(expr)}   ({meaning})")

    print("\nStep-by-step for '2 3 + 5 *':")
    print("  push 2, push 3 -> stack [2, 3]")
    print("  '+' pops 3 and 2 -> pushes 5 -> stack [5]")
    print("  push 5 -> stack [5, 5]")
    print("  '*' pops 5 and 5 -> pushes 25 -> answer 25")
