"""
02 - Row-Major vs Column-Major Address (AKTU KCS-301 / BCS-301, Unit 1)
------------------------------------------------------------------------------
WHAT:  How to find the memory address of any element of a 1-D, 2-D or 3-D
       array, in row-major and in column-major order.
WHY IT MATTERS: A favourite theory + numerical question in AKTU exams.
       "Given base address B and element size w, find the address of
       A[i][j]" appears almost every year.
HOW IT WORKS: Arrays are stored flat in memory. Row-major stores a whole
       row, then the next row. Column-major stores a whole column first.
       The formulae below just count how many elements come BEFORE the one
       we want, then multiply by the size of one element.
"""

# B = base address (address of the first element), w = size of one element.


def address_1d(base, size, i):
    """Address of A[i] in a 1-D array.            O(1)."""
    return base + i * size


def address_2d_row_major(base, size, cols, i, j):
    """Address of A[i][j], row-major: skip i full rows, then j elements."""
    return base + (i * cols + j) * size


def address_2d_col_major(base, size, rows, i, j):
    """Address of A[i][j], column-major: skip j full columns, then i elements."""
    return base + (j * rows + i) * size


def address_3d_row_major(base, size, rows, cols, i, j, k):
    """Address of A[i][j][k], row-major (3-D)."""
    return base + (i * rows * cols + j * cols + k) * size


def address_3d_col_major(base, size, rows, cols, i, j, k):
    """Address of A[i][j][k], column-major (3-D)."""
    return base + (k * rows * cols + j * rows + i) * size


def show_layout(rows, cols, order):
    """Print the order in which a 2-D array's elements sit in memory."""
    print(f"  {order} order:", end=" ")
    if order == "row-major":
        for i in range(rows):
            for j in range(cols):
                print(f"A[{i}][{j}]", end="  ")
    else:  # column-major: outer loop is the column
        for j in range(cols):
            for i in range(rows):
                print(f"A[{i}][{j}]", end="  ")
    print()


if __name__ == "__main__":
    print("=== Row-Major vs Column-Major Address ===")
    B, w = 1000, 4            # base address 1000, each int takes 4 bytes

    # 1-D array: A[5] -> address = 1000 + 5*4 = 1020
    print("1-D  : A[5]  =", address_1d(B, w, 5))

    # 2-D array with 4 rows and 5 columns, element A[2][3]
    rows, cols = 4, 5
    print("2-D row-major    : A[2][3] =", address_2d_row_major(B, w, cols, 2, 3))
    print("2-D column-major : A[2][3] =", address_2d_col_major(B, w, rows, 2, 3))
    print("  (Same element, different address - the storage order differs!)")

    # 3-D array 3 x 4 x 5, element A[1][2][3]
    print("3-D row-major    : A[1][2][3] =", address_3d_row_major(B, w, 3, 4, 1, 2, 3))
    print("3-D column-major : A[1][2][3] =", address_3d_col_major(B, w, 3, 4, 1, 2, 3))

    print("\nMemory layout of a 3 x 4 array:")
    show_layout(3, 4, "row-major")
    show_layout(3, 4, "column-major")
