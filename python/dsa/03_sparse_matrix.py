"""
03 - Sparse Matrix (AKTU KCS-301 / BCS-301, Unit 1: Arrays)
------------------------------------------------------------------------------
WHAT:  Store a mostly-empty matrix efficiently using the triplet form,
       and do transpose and addition on that compact form.
WHY IT MATTERS: A matrix with mostly zeros wastes memory if stored fully.
       The triplet form is a standard exam topic, and it shows the idea
       "store only what matters".
HOW IT WORKS: Instead of the whole matrix we keep a list of triplets
       (row, column, value) for the non-zero entries only. The first
       triplet records the size: (rows, cols, count of non-zero values).
       Transpose swaps row and column in every triplet; addition merges
       two triplet lists, adding values that share the same position.
"""

# A triplet is a small tuple: (row, column, value).


def to_triplet(matrix):
    """Convert a normal 2-D list into triplet form. Time: O(rows * cols)."""
    rows = len(matrix)
    cols = len(matrix[0]) if rows else 0
    triplets = [(rows, cols, 0)]      # header: size + count (filled in later)
    count = 0
    for i in range(rows):
        for j in range(cols):
            if matrix[i][j] != 0:     # keep only non-zero values
                triplets.append((i, j, matrix[i][j]))
                count += 1
    triplets[0] = (rows, cols, count)
    return triplets


def from_triplet(triplets):
    """Convert triplet form back into a normal 2-D list."""
    rows, cols, _ = triplets[0]
    matrix = [[0] * cols for _ in range(rows)]
    for (i, j, value) in triplets[1:]:
        matrix[i][j] = value
    return matrix


def display_matrix(matrix):
    """Print a normal matrix neatly."""
    for row in matrix:
        print("  ", row)


def display_triplet(triplets):
    """Print the triplet list: (row, col, value) per line."""
    print("  (row, col, value)")
    for t in triplets:
        print("  ", t)


def transpose(triplets):
    """Transpose in triplet form: just swap row and column. O(n)."""
    rows, cols, count = triplets[0]
    # New header: rows and cols are swapped, count stays the same.
    result = [(cols, rows, count)]
    # Sort by the new row (old column) so the triplets stay in order.
    for (i, j, value) in sorted(triplets[1:], key=lambda t: (t[1], t[0])):
        result.append((j, i, value))
    return result


def add(a, b):
    """Add two sparse matrices given in triplet form. O(n + m)."""
    rows_a, cols_a, _ = a[0]
    rows_b, cols_b, _ = b[0]
    if (rows_a, cols_a) != (rows_b, cols_b):
        print("Cannot add: matrices have different sizes.")
        return None
    # Put B's values in a dictionary keyed by (row, col) for quick lookup.
    b_values = {(i, j): v for (i, j, v) in b[1:]}
    result = [(rows_a, cols_a, 0)]
    count = 0
    for (i, j, v) in a[1:]:
        total = v + b_values.pop((i, j), 0)   # add B's value if it exists
        if total != 0:
            result.append((i, j, total))
            count += 1
    # Any B entries left over have no partner in A, so they carry over.
    for (i, j), v in sorted(b_values.items()):
        result.append((i, j, v))
        count += 1
    result[0] = (rows_a, cols_a, count)
    return result


if __name__ == "__main__":
    print("=== Sparse Matrix (Triplet Form) ===")
    A = [[0, 0, 3, 0, 4],
         [0, 0, 5, 7, 0],
         [0, 0, 0, 0, 0],
         [0, 2, 6, 0, 0]]
    B = [[0, 0, 1, 0, 0],
         [0, 0, 0, 3, 0],
         [0, 0, 0, 0, 0],
         [0, 4, 0, 0, 9]]

    print("Matrix A (4 x 5, only 6 non-zero values):")
    display_matrix(A)
    print("Triplet form of A:")
    display_triplet(to_triplet(A))

    print("\nTranspose of A (triplet form):")
    display_triplet(transpose(to_triplet(A)))

    print("\nA + B (triplet form):")
    display_triplet(add(to_triplet(A), to_triplet(B)))
    print("A + B as a normal matrix:")
    display_matrix(from_triplet(add(to_triplet(A), to_triplet(B))))
