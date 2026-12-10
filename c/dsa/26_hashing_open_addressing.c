/*
 * 26_hashing_open_addressing.c  (AKTU KCS-301 / BCS-301, Unit 3 - Hashing)
 * --------------------------------------------------------------------------
 * WHAT: A hash table that stores numbers using OPEN ADDRESSING with LINEAR
 *       PROBING - when two keys land in the same slot, we simply try the
 *       next slot, then the next, until we find an empty one.
 * WHY IT MATTERS: Hashing is a favourite exam topic (Unit 3) and the basis
 *       of dictionaries, caches and symbol tables. It gives average O(1)
 *       insert, search and delete - much faster than searching an array.
 * HOW IT WORKS: hash(key) = key % TABLE_SIZE gives the home slot. If that
 *       slot is taken, we walk forward (probing) until we find the key or
 *       an empty slot. Deleted slots are marked with a special flag so a
 *       search does not stop too early.
 *
 * Time complexity: average O(1) for insert/search/delete; worst O(n) when
 * the table is almost full and many keys collide.
 */
#include <stdio.h>

#define SIZE 10          /* size of the hash table */
#define EMPTY -1         /* slot never used */
#define DELETED -2       /* slot used earlier, key deleted */

int table[SIZE];         /* the hash table itself */

/* The hash function: remainder gives a slot number from 0 to SIZE-1. */
int hash(int key) {
    return key % SIZE;
}

/* Put a key in the table. Walk forward from its home slot till an
 * empty (or deleted) slot is found. */
void insertKey(int key) {
    int index = hash(key);
    int start = index;              /* remember where we started */
    while (table[index] != EMPTY && table[index] != DELETED) {
        if (table[index] == key) {  /* key already present */
            printf("  %d already present at slot %d\n", key, index);
            return;
        }
        index = (index + 1) % SIZE; /* linear probing: try next slot */
        if (index == start) {       /* came full circle - table is full */
            printf("  Table is full! Cannot insert %d\n", key);
            return;
        }
    }
    table[index] = key;
    printf("  Inserted %d at slot %d\n", key, index);
}

/* Find a key. Stop when the key is found or an EMPTY slot is reached
 * (an empty slot means the key was never inserted past this point). */
int searchKey(int key) {
    int index = hash(key);
    int start = index;
    while (table[index] != EMPTY) {
        if (table[index] == key)
            return index;           /* found it */
        index = (index + 1) % SIZE;
        if (index == start)
            break;                  /* full circle - not present */
    }
    return -1;                      /* not found */
}

/* Delete a key: mark its slot DELETED (not EMPTY) so that searches for
 * other keys that probed past this slot still work. */
void deleteKey(int key) {
    int index = searchKey(key);
    if (index == -1) {
        printf("  %d not found, cannot delete\n", key);
        return;
    }
    table[index] = DELETED;
    printf("  Deleted %d from slot %d\n", key, index);
}

/* Print the table slot by slot so the learner can SEE the probing. */
void display(void) {
    printf("\n  Hash Table (slot : value)\n");
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == EMPTY)
            printf("  [%d] : ---\n", i);
        else if (table[i] == DELETED)
            printf("  [%d] : <deleted>\n", i);
        else
            printf("  [%d] : %d\n", i, table[i]);
    }
}

int main(void) {
    /* Start with every slot EMPTY. */
    for (int i = 0; i < SIZE; i++)
        table[i] = EMPTY;

    printf("=== Hashing with Linear Probing (Open Addressing) ===\n");
    printf("Table size = %d, hash(key) = key %% %d\n\n", SIZE, SIZE);

    /* These keys collide on purpose: 15, 25, 35 all hash to slot 5,
     * so the learner can watch linear probing in action. */
    printf("Inserting 15, 25, 35, 42, 7, 18:\n");
    insertKey(15);
    insertKey(25);
    insertKey(35);
    insertKey(42);
    insertKey(7);
    insertKey(18);
    display();

    printf("\nSearching:\n");
    int key = 35;
    int pos = searchKey(key);
    printf("  %d found at slot %d\n", key, pos);
    key = 99;
    pos = searchKey(key);
    printf("  %d %s\n", key, (pos == -1) ? "not found" : "found");

    printf("\nDeleting 25:\n");
    deleteKey(25);
    display();

    printf("\nSearching for 35 again (probing must jump over the\n");
    printf("deleted slot, not stop at it):\n");
    pos = searchKey(35);
    printf("  35 found at slot %d  <- delete did not break the search\n", pos);

    return 0;
}
