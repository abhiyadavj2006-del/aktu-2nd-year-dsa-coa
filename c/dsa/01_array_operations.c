/*
 * 01 - Array Operations (Insert, Delete, Search, Traverse, Display)
 * ------------------------------------------------------------------
 * What is this?  The very first data structure: a simple 1-D array,
 * with the basic operations you will use again and again.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Arrays). This is the
 * foundation of almost every other topic, and a favourite exam question.
 * How it works: we keep an array and a count `n` of how many elements
 * are really in it. Insert/delete shift elements left or right to
 * make room or close the gap. Search walks through one by one.
 *
 * Time complexity: traverse/display O(n), search O(n),
 * insert/delete O(n) (because of shifting), access by index O(1).
 * Only standard library headers are used. No input is asked from
 * the user -- all demo data is fixed inside main().
 */
#include <stdio.h>

#define MAX 100   /* largest size our array can ever hold */

/* Print all elements, one after another. This is called "traverse". */
void display(int arr[], int n) {
    int i;
    printf("Array: [ ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("]  (n = %d)\n", n);
}

/* Find `key` and return its position (index), or -1 if it is absent. */
int search(int arr[], int n, int key) {
    int i;
    for (i = 0; i < n; i++) {          /* check every element, in order */
        if (arr[i] == key) {
            return i;                  /* found it -- return where */
        }
    }
    return -1;                         /* loop ended, so it is not here */
}

/* Insert `value` at position `pos`. Returns the new size, or -1 on error. */
int insert(int arr[], int n, int pos, int value) {
    int i;
    if (n >= MAX) {
        printf("Insert failed: array is full.\n");
        return -1;
    }
    if (pos < 0 || pos > n) {
        printf("Insert failed: position %d is not valid.\n", pos);
        return -1;
    }
    /* Step 1: shift everything from `pos` onwards one step to the right,
       starting from the end so we do not overwrite anything. */
    for (i = n; i > pos; i--) {
        arr[i] = arr[i - 1];
    }
    /* Step 2: the gap at `pos` is now free -- put the new value there. */
    arr[pos] = value;
    return n + 1;
}

/* Delete the element at position `pos`. Returns the new size. */
int deleteAt(int arr[], int n, int pos) {
    int i;
    if (pos < 0 || pos >= n) {
        printf("Delete failed: position %d is not valid.\n", pos);
        return -1;
    }
    printf("Deleting %d from position %d.\n", arr[pos], pos);
    /* Shift everything after `pos` one step to the left to close the gap. */
    for (i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    return n - 1;
}

int main(void) {
    /* Demo data, fixed in the program so it runs without any typing. */
    int arr[MAX] = {10, 20, 30, 40, 50};
    int n = 5;
    int index;

    printf("=== 01 - Array Operations (Unit 1) ===\n\n");

    printf("1) Original array:\n");
    display(arr, n);

    printf("\n2) Insert 25 at position 2:\n");
    n = insert(arr, n, 2, 25);
    display(arr, n);

    printf("\n3) Insert 5 at the beginning (position 0):\n");
    n = insert(arr, n, 0, 5);
    display(arr, n);

    printf("\n4) Delete the element at position 3:\n");
    n = deleteAt(arr, n, 3);
    display(arr, n);

    printf("\n5) Search for 40:\n");
    index = search(arr, n, 40);
    if (index != -1) {
        printf("   40 found at index %d.\n", index);
    } else {
        printf("   40 not found.\n");
    }

    printf("\n6) Search for 99 (not present):\n");
    index = search(arr, n, 99);
    if (index != -1) {
        printf("   99 found at index %d.\n", index);
    } else {
        printf("   99 not found.\n");
    }

    printf("\n7) Traverse (visit every element and print it):\n");
    display(arr, n);

    printf("\nDone. Remember: insert/delete are O(n) because elements\n"
           "have to be shifted; direct access arr[i] is O(1).\n");
    return 0;
}
