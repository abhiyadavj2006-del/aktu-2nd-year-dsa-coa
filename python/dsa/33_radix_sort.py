"""
33. Radix Sort
==============
What it is : A sorting algorithm that sorts numbers digit by digit, from
    the least significant digit (units) to the most significant digit --
    without ever comparing two numbers directly.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). It is the only
    syllabus sort that is not comparison-based, and it can sort in linear
    time for fixed-size numbers.
How it works: (1) Find the biggest number to know how many digits to do.
    (2) For each digit place (units, tens, hundreds, ...), group the numbers
    into 10 buckets by that digit (a stable counting sort) and collect them
    back in bucket order. After the last digit place, the list is sorted.
Time complexity: Best O(d * (n + k)), Average O(d * (n + k)),
    Worst O(d * (n + k)) where d = number of digits, k = 10 (digit values).
    Space: O(n + k) for the buckets. Stable: yes.
    Limitation: works directly only on non-negative integers.
"""


def counting_sort_by_digit(arr, place):
    """Stable sort of `arr` by the digit at `place` (1 = units, 10 = tens...).

    This is counting sort used as a helper: we count how many numbers have
    each digit 0-9, then place them in order, scanning from the end so the
    sort stays stable (equal digits keep their previous order).
    """
    n = len(arr)
    output = [0] * n
    count = [0] * 10  # one counter for each digit 0-9

    # Count how many numbers have each digit at this place.
    for num in arr:
        digit = (num // place) % 10
        count[digit] += 1

    # Turn counts into positions: count[d] becomes "how many numbers have
    # a digit <= d", i.e. where that digit's group ends in the output.
    for d in range(1, 10):
        count[d] += count[d - 1]

    # Place numbers into the output, scanning from the end for stability.
    for i in range(n - 1, -1, -1):
        digit = (arr[i] // place) % 10
        count[digit] -= 1
        output[count[digit]] = arr[i]
    return output


def radix_sort(arr):
    """Return a NEW sorted list using radix sort (original is unchanged)."""
    if not arr:
        return []
    max_num = max(arr)
    place = 1  # start with the units digit
    result = list(arr)
    while max_num // place > 0:
        result = counting_sort_by_digit(result, place)
        print(f"  After sorting by place {place}: {result}")
        place *= 10  # move to the next digit (tens, then hundreds, ...)
    return result


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    sorted_data = radix_sort(data)
    print("After sorting: ", sorted_data)
