/*
 * 25 - Hashing with Separate Chaining (Collision Demo)
 * ------------------------------------------------------
 * What is this?  A HASH TABLE: instead of searching, we COMPUTE
 * where a key belongs. A hash function turns the key into a table
 * index (here: key % TABLE_SIZE). Different keys can land in the
 * same slot -- that is a COLLISION. With SEPARATE CHAINING, each
 * slot holds a small linked list (a "chain") of all keys that
 * hashed there. (This builds on the linked list from file 04.)
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 3 (Hashing).
 * Hashing is how dictionaries, caches and symbol tables work,
 * and collisions + chaining are a standard exam topic.
 * How it works: insert adds the key to the chain at its slot;
 * search walks only that one short chain; delete removes the
 * node from the chain. A good hash spreads keys evenly, so
 * chains stay short and search stays near O(1).
 *
 * Time complexity: average O(1) for insert/search/delete when
 * chains are short; worst O(n) if everything collides.
 * Only standard library headers are used. Demo keys are fixed.
 */
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 7   /* small on purpose, so collisions actually happen */

/* One node in a chain (same idea as file 04). */
typedef struct Node {
    int key;
    struct Node *next;
} Node;

/* The table: an array of chain heads (one per slot). */
Node *table[TABLE_SIZE];

/* The hash function: the remainder when divided by the table size. */
int hash(int key) {
    return key % TABLE_SIZE;
}

void init_table(void) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }
}

/* Insert a key at the HEAD of its chain. */
void insert(int key) {
    int slot = hash(key);
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Insert %d: memory full!\n", key);
        return;
    }
    p->key = key;
    p->next = table[slot];   /* new node points to the old chain */
    table[slot] = p;         /* slot now starts at the new node */
    printf("   Insert %d -> slot %d (hash %d %% %d = %d).\n",
           key, slot, key, TABLE_SIZE, slot);
}

/* Search: only the chain at this key's slot is walked. */
int search(int key, int *comparisons) {
    int slot = hash(key);
    Node *temp = table[slot];
    *comparisons = 0;
    while (temp != NULL) {
        (*comparisons)++;
        if (temp->key == key) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

/* Delete a key from its chain. */
void delete_key(int key) {
    int slot = hash(key);
    Node *temp = table[slot], *prev = NULL;
    while (temp != NULL && temp->key != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("   Delete %d: not found (slot %d).\n", key, slot);
        return;
    }
    if (prev == NULL) {
        table[slot] = temp->next;   /* deleting the head of the chain */
    } else {
        prev->next = temp->next;    /* skip over the deleted node */
    }
    free(temp);
    printf("   Delete %d: removed from slot %d.\n", key, slot);
}

/* Print every slot and its chain. */
void display(void) {
    int i;
    Node *temp;
    printf("Hash table (slot: chain):\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        printf("   slot %d: ", i);
        temp = table[i];
        if (temp == NULL) {
            printf("(empty)");
        }
        while (temp != NULL) {
            printf("%d -> ", temp->key);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void free_table(void) {
    int i;
    Node *temp;
    for (i = 0; i < TABLE_SIZE; i++) {
        while (table[i] != NULL) {
            temp = table[i];
            table[i] = table[i]->next;
            free(temp);
        }
    }
}

int main(void) {
    /* Keys chosen so that 15, 22 and 29 ALL hash to slot 1:
       15%7=1, 22%7=1, 29%7=1 -- a deliberate collision demo. */
    int keys[] = {15, 22, 29, 10, 31, 8};
    int i, count = 6, comparisons;

    printf("=== 25 - Hashing with Separate Chaining (Unit 3) ===\n\n");
    printf("Hash function: key %% %d. Table size %d (small, so\n"
           "collisions are easy to see).\n\n", TABLE_SIZE, TABLE_SIZE);

    printf("1) Insert keys 15, 22, 29, 10, 31, 8:\n");
    for (i = 0; i < count; i++) {
        insert(keys[i]);
    }
    printf("\n");
    display();

    printf("\n2) Collision demo: 15, 22, 29 and 8 all landed in slot 1\n"
           "   (15%%7=1, 22%%7=1, 29%%7=1, 8%%7=1), so slot 1 holds a\n"
           "   chain of 4 nodes. That is separate chaining: collisions\n"
           "   are stored, not avoided.\n");

    printf("\n3) Search for 22 (in the crowded chain):\n");
    if (search(22, &comparisons)) {
        printf("   22 found after %d comparison(s) -- only its own\n"
               "   chain was checked, not the whole table.\n", comparisons);
    }

    printf("\n4) Search for 99 (absent):\n");
    if (!search(99, &comparisons)) {
        printf("   99 not found after %d comparison(s) in slot %d.\n",
               comparisons, hash(99));
    }

    printf("\n5) Delete 22 (a middle node of the chain in slot 1):\n");
    delete_key(22);
    display();

    printf("\nKey idea: a good hash function spreads keys out, so\n"
           "chains stay short and search stays near O(1). A bad\n"
           "hash (or a tiny table) makes long chains -- and search\n"
           "slides back towards O(n).\n");
    free_table();
    return 0;
}
