# AKTU 2nd Year — DSA + COA (C and Python)

All coding and algorithms from the **AKTU BTech CSE 2nd-year (Semester 3)** syllabus,
implemented in **both C and Python** — kept in separate folders, as two parallel tracks.

- **DSA** — Data Structures, AKTU **KCS-301 / BCS-301** (4 credits, 3-1-0)
- **COA** — Computer Organization and Architecture, AKTU **KCS-302 / BCS-302** (4 credits, 3-1-0)

Syllabus source: official AKTU BTech 2nd Year CSE syllabus, effective 2023-24
(aktu.ac.in; unit-wise pages verified 2026-12-10).

> **First-time learner?** Start with the Learning Path below. Every program is
> beginner-friendly: simple readable code, plain-language comments explaining the
> concept and each step, a header comment on every file (what it is, why it
> matters for the exam, how it works), and programs ordered basic → advanced.
> No program needs any input from you — each one runs a built-in demo and prints
> its output. Standard library only, nothing to install.

## Folder layout

```
aktu-2nd-year-dsa-coa/
├── README.md
├── c/
│   ├── dsa/        # 50 C programs — Data Structures (KCS-301)
│   └── coa/        # 23 C programs — Computer Organization & Architecture (KCS-302)
└── python/
    ├── dsa/        # 50 Python programs — same DSA set, in Python
    └── coa/        # 23 Python programs — same COA set, in Python
```

**Total: 146 programs** — 73 in C, 73 in Python. The C and Python sets mirror each
other file-for-file (same numbers, same names), so you can learn a topic in one
language and immediately see the same idea in the other.

| Folder | Programs |
|---|---|
| `c/dsa/` | 50 |
| `python/dsa/` | 50 |
| `c/coa/` | 23 |
| `python/coa/` | 23 |

## How to run

**C** — compile with GCC (no extra libraries needed):

```bash
gcc -Wall -o program c/dsa/01_array_operations.c
./program
```

**Python** — just run it:

```bash
python3 python/dsa/01_array_operations.py
```

Every program prints its own demo output. No `scanf`/`input()` anywhere — nothing
waits for you to type anything.

## Syllabus mapping — DSA (KCS-301 / BCS-301)

| Unit | Topics (syllabus) | Programs |
|---|---|---|
| **Unit 1** — Introduction, ADT, Arrays, Linked Lists | Terminology, data organization, built-in C data types; algorithm efficiency, time/space complexity, Big O / Θ / Ω, time-space trade-off, ADT; arrays (single & multidimensional, row-major & column-major, index formulae 1-D/2-D/3-D/n-D, sparse matrices); linked lists (array & pointer implementation, singly, doubly, circular; insert/delete/traverse; polynomial representation, add/sub/mul, single & two variables) | `01`–`09` |
| **Unit 2** — Stacks, Queues | Stack ADT, push/pop, array & linked implementation; prefix/postfix expressions, postfix evaluation; recursion (principles, tail recursion, removal of recursion; binary search, Fibonacci, Tower of Hanoi; iteration vs recursion); queues (create/add/delete/full/empty, circular, array & linked implementation, deque, priority queue) | `10`–`21` |
| **Unit 3** — Searching & Sorting | Sequential search, index sequential search, binary search; hashing & collision resolution; insertion, selection, bubble, quick, merge, heap, radix sort | `22`–`33` |
| **Unit 4** — Trees | Terminology, binary trees (array & linked representation), BST, strictly & complete binary trees, extended binary trees; inorder/preorder/postorder traversals, constructing a tree from traversals; BST insert/delete/search/modify; threaded binary trees; Huffman coding; AVL tree, B-tree, binary heaps | `34`–`42` |
| **Unit 5** — Graphs & Graph Traversal | Terminology, adjacency matrix/list representations; BFS, DFS, connected components, spanning trees; Prim's & Kruskal's MST; transitive closure (Warshall) & shortest path (Dijkstra) | `43`–`50` |

### DSA program list (`c/dsa/` and `python/dsa/` — same 50)

| # | Program | Unit |
|---|---|---|
| 01 | Array operations (insert, delete, search, traverse) | 1 |
| 02 | Row-major / column-major address & index formulae | 1 |
| 03 | Sparse matrix (triplet representation, transpose, add) | 1 |
| 04 | Singly linked list | 1 |
| 05 | Doubly linked list | 1 |
| 06 | Circular linked list | 1 |
| 07 | Polynomial — single variable (add, subtract, multiply) | 1 |
| 08 | Polynomial — two variables (represent, add) | 1 |
| 09 | Time & space complexity demo (measured growth) | 1 |
| 10 | Stack using array | 2 |
| 11 | Stack using linked list | 2 |
| 12 | Infix to postfix conversion | 2 |
| 13 | Infix to prefix conversion | 2 |
| 14 | Postfix expression evaluation | 2 |
| 15 | Tower of Hanoi (recursion) | 2 |
| 16 | Fibonacci — recursion vs iteration | 2 |
| 17 | Queue using array | 2 |
| 18 | Queue using linked list | 2 |
| 19 | Circular queue | 2 |
| 20 | Deque (double-ended queue) | 2 |
| 21 | Priority queue | 2 |
| 22 | Linear (sequential) search | 3 |
| 23 | Index sequential search | 3 |
| 24 | Binary search (iterative & recursive) | 3 |
| 25 | Hashing with chaining (collision resolution) | 3 |
| 26 | Hashing with open addressing (linear probing) | 3 |
| 27 | Bubble sort | 3 |
| 28 | Selection sort | 3 |
| 29 | Insertion sort | 3 |
| 30 | Merge sort | 3 |
| 31 | Quick sort | 3 |
| 32 | Heap sort | 3 |
| 33 | Radix sort | 3 |
| 34 | Binary tree — array representation | 4 |
| 35 | Binary tree traversals (inorder, preorder, postorder) | 4 |
| 36 | Binary search tree (insert, delete, search, modify) | 4 |
| 37 | Construct tree from inorder + preorder traversals | 4 |
| 38 | Threaded binary tree | 4 |
| 39 | Huffman coding | 4 |
| 40 | AVL tree (rotations, balance check) | 4 |
| 41 | B-tree (insert, search, display) | 4 |
| 42 | Binary heap (min-heap, max-heap, heapify) | 4 |
| 43 | Graph representations (adjacency matrix & list) | 5 |
| 44 | Breadth-first search (BFS) | 5 |
| 45 | Depth-first search (DFS) | 5 |
| 46 | Connected components | 5 |
| 47 | Prim's minimum spanning tree | 5 |
| 48 | Kruskal's minimum spanning tree | 5 |
| 49 | Dijkstra's shortest path | 5 |
| 50 | Warshall's transitive closure | 5 |

## Syllabus mapping — COA (KCS-302 / BCS-302)

| Unit | Topics (syllabus) | Programs |
|---|---|---|
| **Unit 1** — Introduction | Functional units of a digital system and their interconnections, buses, bus architecture, types of buses, bus arbitration; register, bus and memory transfer; processor organization, general registers organization, stack organization, addressing modes | `01`–`04` |
| **Unit 2** — Arithmetic & Logic Unit | Look-ahead carry adders; multiplication — signed operand multiplication, Booth's algorithm, array multiplier; division and logic operations; floating-point arithmetic, ALU design; IEEE Standard for Floating Point Numbers | `05`–`11` |
| **Unit 3** — Control Unit | Instruction types, formats, instruction cycles and sub-cycles (fetch, execute), micro-operations, execution of a complete instruction; program control, RISC, pipelining; hardwired and microprogrammed control, microprogramme sequencing, horizontal and vertical microprogramming | `12`–`14` |
| **Unit 4** — Memory | Basic concept and hierarchy, semiconductor RAM, 2D & 2½D memory organization, ROM; cache memories — concept, design issues & performance, address mapping and replacement; auxiliary memories (magnetic disk, tape, optical disks); virtual memory — concept and implementation | `15`–`20` |
| **Unit 5** — Input / Output | Peripheral devices, I/O interface, I/O ports; interrupts — hardware, types, exceptions; modes of data transfer — programmed I/O, interrupt-initiated I/O, Direct Memory Access; I/O channels and processors; serial communication — synchronous & asynchronous, standard interfaces | `21`–`23` |

### COA program list (`c/coa/` and `python/coa/` — same 23)

| # | Program | Unit |
|---|---|---|
| 01 | Number-system conversions (decimal/binary/octal/hex) | 1 |
| 02 | Binary arithmetic — 1's & 2's complement, signed add/sub | 1 |
| 03 | Addressing modes simulation | 1 |
| 04 | Register & bus transfer simulation | 1 |
| 05 | Carry-lookahead adder vs ripple-carry adder | 2 |
| 06 | Booth's multiplication (signed, step-by-step) | 2 |
| 07 | Array multiplier | 2 |
| 08 | Restoring division | 2 |
| 09 | Non-restoring division | 2 |
| 10 | IEEE 754 floating-point encode/decode | 2 |
| 11 | ALU simulation (AND, OR, XOR, NOT, ADD, SUB, shifts) | 2 |
| 12 | Instruction cycle — fetch-decode-execute simulation | 3 |
| 13 | Pipelining demo (5-stage, stalls & hazards) | 3 |
| 14 | Microprogrammed control (horizontal vs vertical) | 3 |
| 15 | Cache — direct-mapped | 4 |
| 16 | Cache — fully associative | 4 |
| 17 | Cache — set-associative (2-way) | 4 |
| 18 | Cache replacement policies (LRU vs FIFO) | 4 |
| 19 | Virtual memory & paging (page table + TLB) | 4 |
| 20 | Memory hierarchy — AMAT calculation | 4 |
| 21 | Programmed I/O vs interrupt-initiated I/O | 5 |
| 22 | DMA transfer (cycle stealing vs burst mode) | 5 |
| 23 | Serial communication (async frame, parity check) | 5 |

## Learning path — kis order me padhna hai

Files are already numbered in learning order. **Do DSA first, then COA** — DSA
teaches you how data is organized; COA teaches you how the machine underneath
actually runs it.

### DSA path (50 steps, in file order)

1. **Week 1 — Basics & arrays (01–03):** arrays, how memory addresses are
   calculated (row/column major), sparse matrices.
2. **Week 2 — Linked lists (04–08):** singly → doubly → circular → polynomials
   (each one builds on the previous list).
3. **Week 3 — Stacks, queues, recursion (10–21):** stack (array, then linked) →
   infix/postfix → Tower of Hanoi & Fibonacci (recursion) → queues, circular
   queue, deque, priority queue. (Do `09` complexity demo alongside — it explains
   *why* one approach is faster than another.)
4. **Week 4 — Searching, hashing, sorting (22–33):** linear → index sequential →
   binary search → hashing (chaining, then open addressing) → the 7 sorts,
   easiest first: bubble → selection → insertion → merge → quick → heap → radix.
5. **Week 5 — Trees (34–42):** array representation → traversals → BST → building
   a tree from traversals → threaded trees → Huffman coding → AVL → B-tree →
   heaps.
6. **Week 6 — Graphs (43–50):** representations → BFS → DFS → connected
   components → Prim's → Kruskal's → Dijkstra → Warshall. Compare Prim's vs
   Kruskal's on the same graph — both give the same MST cost.

**Tip:** after each program, change the demo data (the hardcoded array/numbers at
the bottom) and re-run — that is how the idea sticks.

### COA path (23 steps, in file order)

1. **Week 1 — Numbers & the machine (01–04):** number-system conversions →
   complements & binary arithmetic → addressing modes → register/bus transfer.
2. **Week 2 — The ALU (05–11):** adders (carry-lookahead) → Booth's multiplication
   → array multiplier → division (restoring, then non-restoring) → IEEE 754 floats
   → full ALU simulation.
3. **Week 3 — Control (12–14):** instruction cycle → pipelining → microprogrammed
   control.
4. **Week 4 — Memory (15–20):** direct-mapped → associative → set-associative
   cache (same address trace, so you can compare hit rates) → replacement
   policies → virtual memory & paging → AMAT.
5. **Week 5 — I/O (21–23):** programmed vs interrupt I/O → DMA → serial
   communication.

### C or Python first?

Pick either — the two tracks mirror each other. If you are new to programming,
start with the **Python** track (shorter, easier to read), then read the same
numbered file in **C** to see how the same idea looks with manual memory
management. If your AKTU lab is in C (KCS-351 Data Structures Using C Lab),
start with the **C** track.

## Verification

All 146 programs were run and verified on 2026-12-10: every C file compiles
clean with `gcc -Wall` (zero warnings) and runs clean; every Python file runs
clean with `python3`. Cross-checks included: Prim's and Kruskal's agree on MST
cost, Dijkstra distances match hand computation, Booth's/division/IEEE 754
results match known answers, cache hit rates compared across mapping schemes.

One known simplification: in `13_infix_to_prefix` (both languages) the `^`
(power) operator is treated with the standard textbook simplification under the
reversal method; all non-`^` cases are verified correct.
