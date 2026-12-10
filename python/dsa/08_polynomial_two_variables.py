"""
08 - Polynomial in Two Variables (AKTU KCS-301 / BCS-301, Unit 1)
------------------------------------------------------------------------------
WHAT:  Represent a polynomial in TWO variables (x and y), like
       3x^2y + 5xy^2 + 2, and add two such polynomials.
WHY IT MATTERS: Extends file 07 to two variables - the syllabus lists
       polynomials as a linked-list application, and the two-variable
       form shows the same idea scales to more complex terms.
HOW IT WORKS: Each node holds one term: (coefficient, x-exponent,
       y-exponent). Two terms are "like terms" only when BOTH exponents
       match. Addition walks both lists and merges like terms, just as
       in the one-variable case, but comparing a pair of exponents.
"""

# A node here holds one term: coefficient, exponent of x, exponent of y.


class Term:
    """One term, e.g. 3x^2y -> coeff=3, exp_x=2, exp_y=1."""

    def __init__(self, coeff, exp_x, exp_y):
        self.coeff = coeff
        self.exp_x = exp_x
        self.exp_y = exp_y
        self.next = None


class Polynomial2D:
    """A two-variable polynomial as a linked list of terms.
    Terms are kept sorted by (x-exponent, then y-exponent), biggest first."""

    def __init__(self):
        self.head = None

    @classmethod
    def from_terms(cls, terms):
        """Build from a list of (coeff, exp_x, exp_y) triples."""
        poly = cls()
        for coeff, exp_x, exp_y in sorted(terms, key=lambda t: (-t[1], -t[2])):
            poly.add_term(coeff, exp_x, exp_y)
        return poly

    def add_term(self, coeff, exp_x, exp_y):
        """Add one term, merging if a term with the same exponents exists."""
        if coeff == 0:
            return
        new_node = Term(coeff, exp_x, exp_y)
        if self.head is None:
            self.head = new_node
            return
        current = self.head
        previous = None
        # Walk while the current term is "bigger" (higher exponents).
        while current is not None and (current.exp_x, current.exp_y) > (exp_x, exp_y):
            previous = current
            current = current.next
        if current is not None and (current.exp_x, current.exp_y) == (exp_x, exp_y):
            current.coeff += coeff        # like terms: add coefficients
            if current.coeff == 0:
                if previous is None:
                    self.head = current.next
                else:
                    previous.next = current.next
            return
        new_node.next = current
        if previous is None:
            self.head = new_node
        else:
            previous.next = new_node

    def add(self, other):
        """Add two two-variable polynomials. Time: O(n + m)."""
        result = Polynomial2D()
        current = self.head
        while current is not None:
            result.add_term(current.coeff, current.exp_x, current.exp_y)
            current = current.next
        current = other.head
        while current is not None:
            result.add_term(current.coeff, current.exp_x, current.exp_y)
            current = current.next
        return result

    def __str__(self):
        """Print like 3x^2y + 5xy^2 + 2."""
        if self.head is None:
            return "0"
        parts = []
        current = self.head
        while current is not None:
            coeff, ex, ey = current.coeff, current.exp_x, current.exp_y
            term = f"{coeff}"
            if ex == 1:
                term += "x"
            elif ex > 1:
                term += f"x^{ex}"
            if ey == 1:
                term += "y"
            elif ey > 1:
                term += f"y^{ey}"
            parts.append(term)
            current = current.next
        return " + ".join(parts).replace("+ -", "- ")


if __name__ == "__main__":
    print("=== Polynomial in Two Variables ===")
    # P = 3x^2y + 5xy^2 + 2,  Q = 2x^2y - 5xy^2 + 4y
    p = Polynomial2D.from_terms([(3, 2, 1), (5, 1, 2), (2, 0, 0)])
    q = Polynomial2D.from_terms([(2, 2, 1), (-5, 1, 2), (4, 0, 1)])
    print("P =", p)
    print("Q =", q)
    print("P + Q =", p.add(q))
    print("  (5xy^2 and -5xy^2 cancelled; 3x^2y + 2x^2y = 5x^2y)")

    # 3x^2y and 3xy^2 are NOT like terms (exponents differ), so both stay:
    r = Polynomial2D.from_terms([(3, 2, 1), (3, 1, 2)])
    print("\n3x^2y + 3xy^2 =", r)
