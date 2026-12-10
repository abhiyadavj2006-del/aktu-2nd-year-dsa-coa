/*
 * 39_huffman_coding.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: Huffman Coding - a way to compress text by giving SHORT codes
 *       to frequent characters and LONG codes to rare ones (like Morse
 *       code). It builds a special binary tree from character
 *       frequencies and reads the code off the path from the root.
 * WHY IT MATTERS: A standard Unit 4 application of trees, and the idea
 *       behind real compression (ZIP, JPEG, MP3). A very common exam
 *       question: "find Huffman codes for these frequencies".
 * HOW IT WORKS: Put every character in a min-heap by frequency.
 *       Repeatedly take the TWO smallest nodes, join them under a new
 *       parent (frequency = sum), and push the parent back. When one
 *       node is left, it is the Huffman tree root. Code = path from
 *       root: left = 0, right = 1.
 *
 * Time complexity: O(n log n) with a heap, n = number of characters.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256

/* One node of the Huffman tree. Internal nodes have ch = '\0'. */
struct Node {
    char ch;
    int freq;
    struct Node *left, *right;
};

struct Node *newNode(char ch, int freq) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->ch = ch;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* --- A tiny min-heap (priority queue) of tree nodes, smallest
 *     frequency at the top. Only the operations we need are here. --- */
struct Node *heap[MAX_CHARS];
int heapSize = 0;

void heapSwap(int i, int j) {
    struct Node *temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

/* Push a node into the heap, bubbling it up to its place. */
void heapPush(struct Node *node) {
    heap[heapSize] = node;
    int i = heapSize;
    heapSize++;
    while (i > 0 && heap[(i - 1) / 2]->freq > heap[i]->freq) {
        heapSwap(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

/* Pop the smallest node, then fix the heap. */
struct Node *heapPop(void) {
    struct Node *top = heap[0];
    heapSize--;
    heap[0] = heap[heapSize];
    int i = 0;
    while (1) {
        int smallest = i;
        int left = 2 * i + 1, right = 2 * i + 2;
        if (left < heapSize && heap[left]->freq < heap[smallest]->freq)
            smallest = left;
        if (right < heapSize && heap[right]->freq < heap[smallest]->freq)
            smallest = right;
        if (smallest == i)
            break;
        heapSwap(i, smallest);
        i = smallest;
    }
    return top;
}

/* Walk the Huffman tree and print each character's code.
 * 'code' holds the 0/1 path so far; going left adds '0', right adds '1'. */
void printCodes(struct Node *root, char code[], int depth) {
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL) {
        code[depth] = '\0';             /* end of the code string */
        printf("  '%c' (freq %2d): %s\n", root->ch, root->freq, code);
        return;
    }
    code[depth] = '0';
    printCodes(root->left, code, depth + 1);
    code[depth] = '1';
    printCodes(root->right, code, depth + 1);
}

int main(void) {
    /* Example from the classic textbook (frequencies of 6 letters). */
    char chars[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int freqs[]  = {5, 9, 12, 13, 16, 45};
    int n = sizeof(chars) / sizeof(chars[0]);

    printf("=== Huffman Coding ===\n");
    printf("Characters and frequencies:\n");
    for (int i = 0; i < n; i++)
        printf("  '%c' : %d\n", chars[i], freqs[i]);

    /* Step 1: every character becomes a one-node tree in the heap. */
    for (int i = 0; i < n; i++)
        heapPush(newNode(chars[i], freqs[i]));

    /* Step 2: repeatedly join the two smallest trees until one is left. */
    while (heapSize > 1) {
        struct Node *left = heapPop();   /* smallest frequency */
        struct Node *right = heapPop();  /* second smallest */
        struct Node *parent = newNode('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        printf("  Joined %d + %d = %d\n", left->freq, right->freq, parent->freq);
        heapPush(parent);
    }

    struct Node *root = heapPop();       /* the finished Huffman tree */
    printf("\nHuffman codes (left = 0, right = 1):\n");
    char code[100];
    printCodes(root, code, 0);

    printf("\nNotice: 'f' (most frequent, 45) gets the shortest code (0),\n");
    printf("while rare 'a' and 'b' get the longest codes. That is the\n");
    printf("whole idea of Huffman compression.\n");
    return 0;
}
