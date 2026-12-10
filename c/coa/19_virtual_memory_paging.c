/* ============================================================================
 * 19_virtual_memory_paging.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Simulates virtual memory with paging: a page table and a small
 *        TLB (Translation Lookaside Buffer) translate virtual addresses
 *        into physical addresses, and count page faults.
 * WHY IT MATTERS: Virtual memory is how every program gets its own
 *        address space. Exams ask you to translate a virtual address
 *        (page number + offset) into a physical address, and to say when
 *        a page fault happens. This does both, with and without a TLB.
 * HOW IT WORKS: Page size 16 bytes (offset = 4 bits). Virtual address =
 *        page number + offset. The page table maps each virtual page to a
 *        physical frame (or -1 = not in memory = page fault). The TLB is
 *        a tiny cache of recent translations: a TLB hit skips the table.
 * ========================================================================== */
#include <stdio.h>

#define PAGE_SIZE 16
#define NUM_PAGES 8
#define NUM_FRAMES 4
#define TLB_SIZE 4

int page_table[NUM_PAGES];   /* virtual page -> physical frame, -1 = not loaded */
int tlb_page[TLB_SIZE];      /* TLB entries: virtual page */
int tlb_frame[TLB_SIZE];     /* TLB entries: physical frame */
int tlb_valid[TLB_SIZE];
int next_frame = 0;          /* next free physical frame */
int tlb_next = 0;            /* round-robin slot for new TLB entries */

/* Translate one virtual address. Prints every step. Returns 1 on page fault. */
int translate(int vaddr) {
    int page = vaddr / PAGE_SIZE;      /* high bits = page number */
    int offset = vaddr % PAGE_SIZE;    /* low bits  = offset inside the page */
    int i, frame = -1, tlb_hit = 0;

    printf("VA %3d: page %d, offset %d. ", vaddr, page, offset);
    /* 1. Check the TLB first (fast path). */
    for (i = 0; i < TLB_SIZE; i++)
        if (tlb_valid[i] && tlb_page[i] == page) { frame = tlb_frame[i]; tlb_hit = 1; }
    if (tlb_hit) {
        printf("TLB HIT -> frame %d. ", frame);
    } else {
        printf("TLB miss. Page table: ");
        frame = page_table[page];
        if (frame == -1) {
            /* PAGE FAULT: the page is on disk, load it into a frame. */
            frame = next_frame % NUM_FRAMES;
            printf("page %d NOT in memory -> PAGE FAULT! Loaded into frame %d. ", page, frame);
            /* If that frame held another page, that page is evicted now. */
            for (i = 0; i < NUM_PAGES; i++) {
                if (page_table[i] == frame) {
                    /* Also drop the evicted page from the TLB, or the TLB
                     * would keep pointing at a frame that no longer holds it. */
                    int k;
                    for (k = 0; k < TLB_SIZE; k++)
                        if (tlb_valid[k] && tlb_page[k] == i) tlb_valid[k] = 0;
                    page_table[i] = -1;
                }
            }
            page_table[page] = frame;
            next_frame++;
        } else {
            printf("page %d -> frame %d. ", page, frame);
        }
        /* Put this translation in the TLB for next time. */
        tlb_page[tlb_next] = page; tlb_frame[tlb_next] = frame; tlb_valid[tlb_next] = 1;
        tlb_next = (tlb_next + 1) % TLB_SIZE;
    }
    int paddr = frame * PAGE_SIZE + offset;
    printf("PA = %d x %d + %d = %d\n", frame, PAGE_SIZE, offset, paddr);
    return (frame == -1) ? 1 : 0;
}

int main(void) {
    int trace[] = {0, 16, 32, 0, 48, 16, 64, 0, 80, 32};
    int n = sizeof(trace) / sizeof(trace[0]);
    int i, faults = 0;

    for (i = 0; i < NUM_PAGES; i++) page_table[i] = -1;
    for (i = 0; i < TLB_SIZE; i++) { tlb_valid[i] = 0; tlb_page[i] = -1; tlb_frame[i] = -1; }
    /* Pages 0, 1, 2 start already loaded (frames 0, 1, 2). */
    page_table[0] = 0; page_table[1] = 1; page_table[2] = 2; next_frame = 3;

    printf("=== Virtual Memory Paging + TLB (Unit 4) ===\n");
    printf("Page size %d bytes, %d virtual pages, %d physical frames, TLB %d entries.\n",
           PAGE_SIZE, NUM_PAGES, NUM_FRAMES, TLB_SIZE);
    printf("Pre-loaded: page 0 -> frame 0, page 1 -> frame 1, page 2 -> frame 2.\n\n");
    for (i = 0; i < n; i++) {
        /* Count faults by checking the table before translating. */
        int page = trace[i] / PAGE_SIZE;
        if (page_table[page] == -1) faults++;
        translate(trace[i]);
    }
    printf("\nPage faults = %d out of %d accesses.\n", faults, n);
    printf("A TLB hit saves a page-table lookup; a page fault costs a\n");
    printf("whole disk read - thousands of times slower than a TLB hit.\n");
    printf("That is why programs try to use nearby addresses (locality).\n");
    return 0;
}
