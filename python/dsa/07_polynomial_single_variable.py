"""
07 - Polynomial in One Variable (AKTU KCS-301 / BCS-301, Unit 1)
------------------------------------------------------------------------------
WHAT:  Represent a polynomial like 3x^2 + 5x + 2 and add, subtract and
       multiply two such polynomials using a linked list.
WHY IT MATTERS: The classic "linked list application" in the syllabus.
       Exams love asking to add two polynomials with linked lists, because
       it tests both list handling and matching terms by exponent.
HOW IT WORKS: Each node holds one term: (coefficient, exponent).
       Terms are kept in decreasing exponent order. To ADD, walk both
       lists together: same exponent -> add coefficients; different
       exponent -> copy the bigger one first. SUBTRACT is add with the
       second polynomial's signs flipped. MULTIPLY: multiply every term
       of the first by every term of the second, then combine like terms.
"""

# A node here holds one term: coefficient and exponent of x.


class Term:
    """One term of a polynomial, e.g. 3x^2 -> coeff=3, exp=2."""

    def __init__(self, coeff, exp):
        self.coeff = coeff
        self.exp = exp
        self.next = None


class Polynomial:
    """A polynomial as a linked list of terms, highest exponent first."""

    def __init__(self):
        self.head = None

    @classmethod
    def from_terms(cls, terms):
        """Build a polynomial from a list of (coeff, exp) pairs."""
        poly = cls()
        # Sort by exponent, biggest first, so the list stays in order.
        for coeff, exp in sorted(terms, key=lambda t: -t[1]):
            poly.add_term(coeff, exp)
        return poly

    def add_term(self, coeff, exp):
        """Add one term, merging with an existing term of the same exponent.
        Time: O(n)."""
        if coeff == 0:
            return
        new_node = Term(coeff, exp)
        if self.head is None or exp > self.head.exp:
            new_node.next = self.head
            self.head = new_node
            return
        current = self.head
        while current.next is not None and current.next.exp > exp:
            current = current.next
        if current.next is not None and current.next.exp == exp:
            # Same exponent: add the coefficients together.
            current.next.coeff += coeff
            if current.next.coeff == 0:
                current.next = current.next.next   # they cancelled out
        else:
            new_node.next = current.next
            current.next = new_node

    def add(self, other):
        """Add two polynomials. Time: O(n + m)."""
        result = Polynomial()
        current = self.head
        while current is not None:
            result.add_term(current.coeff, current.exp)
            current = current.next
        current = other.head
        while current is not None:
            result.add_term(current.coeff, current.exp)
            current = current.next
        return result

    def subtract(self, other):
        """Subtract 'other' from this polynomial: add it with flipped signs."""
        result = Polynomial()
        current = self.head
        while current is not None:
            result.add_term(current.coeff, current.exp)
            current = current.next
        current = other.head
        while current is not None:
            result.add_term(-current.coeff, current.exp)  # flip the sign
            current = current.next
        return result

    def multiply(self, other):
        """Multiply two polynomials: every term x every term. O(n * m)."""
        result = Polynomial()
        first = self.head
        while first is not None:
            second = other.head
            while second is not None:
                # (a*x^p) * (b*x^q) = (a*b) * x^(p+q)
                result.add_term(first.coeff * second.coeff,
                                first.exp + second.exp)
                second = second.next
            first = first.next
        return result

    def __str__(self):
        """Print like 3x^2 + 5x + 2."""
        if self.head is None:
            return "0"
        parts = []
        current = self.head
        while current is not None:
            coeff, exp = current.coeff, current.exp
            if exp == 0:
                parts.append(f"{coeff}")
            elif exp == 1:
                parts.append(f"{coeff}x")
            else:
                parts.append(f"{coeff}x^{exp}")
            current = current.next
        return " + ".join(parts).replace("+ -", "- ")


if __name__ == "__main__":
    print("=== Polynomial in One Variable ===")
    # P = 3x^2 + 5x + 2, Q = 4x^2 - 2x + 1
    p = Polynomial.from_terms([(3, 2), (5, 1), (2, 0)])
    q = Polynomial.from_terms([(4, 2), (-2, 1), (1, 0)])
    print("P =", p)
    print("Q =", q)
    print("P + Q =", p.add(q))
    print("P - Q =", p.subtract(q))
    print("P * Q =", p.multiply(q))

    # A term that cancels out disappears completely:
    r = Polynomial.from_terms([(2, 3), (-2, 3), (7, 0)])
    print("\n2x^3 - 2x^3 + 7 =", r, " (the x^3 terms cancelled)")
