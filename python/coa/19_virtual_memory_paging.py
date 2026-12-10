"""
19 - Virtual Memory and Paging (COA Unit 4)
=============================================
What is this?  A page table and a small TLB (Translation Lookaside Buffer)
that translate virtual addresses to physical addresses, and count page
faults when a page is not in memory at all.
Why it matters: AKTU Unit 4 - virtual memory lets every program believe
it owns the whole memory; paging and the TLB are core exam topics.
How it works: Split the virtual address into page number + offset.
Look the page up in the TLB first (fast); if it is not there, look in
the page table; if it is not there either, that is a PAGE FAULT and the
page must be loaded from disk into a free frame.
"""

# Memory settings - small numbers so the translation is easy to follow.
PAGE_SIZE = 16        # each page (and frame) holds 16 bytes
NUM_FRAMES = 4        # main memory holds only 4 frames
TLB_SIZE = 2          # the TLB caches only 2 translations

# The page table: virtual page -> physical frame (None = not in memory).
# Pages 0, 1 and 2 are loaded; page 3 lives only on disk.
PAGE_TABLE = {0: 0, 1: 1, 2: 2, 3: None, 4: None}
FREE_FRAMES = [3]     # frame 3 is still empty


def translate(virtual_address, tlb):
    """Translate one virtual address, printing each step.

    Returns (physical_address, outcome) where outcome is one of
    'TLB hit', 'TLB miss (page table hit)' or 'PAGE FAULT'.
    """
    page = virtual_address // PAGE_SIZE    # which page?
    offset = virtual_address % PAGE_SIZE   # which byte inside the page?
    print(f"  Virtual address {virtual_address}: page {page}, offset {offset}")
    # Step 1: check the TLB - the fast cache of recent translations.
    if page in tlb:
        frame = tlb[page]
        print(f"    TLB HIT: page {page} -> frame {frame}")
        return frame * PAGE_SIZE + offset, "TLB hit"
    print(f"    TLB miss: page {page} not in TLB {tlb}")
    # Step 2: check the page table.
    frame = PAGE_TABLE.get(page)
    if frame is None:
        # Step 3: PAGE FAULT - load the page from disk into a free frame.
        print(f"    PAGE FAULT: page {page} is on disk, not in memory!")
        if FREE_FRAMES:
            frame = FREE_FRAMES.pop(0)
        else:
            frame = 0     # no free frame: reuse frame 0 (simple replacement)
            print("    No free frame - reusing frame 0")
        PAGE_TABLE[page] = frame
        print(f"    Loaded page {page} from disk into frame {frame}")
        outcome = "PAGE FAULT"
    else:
        print(f"    Page table: page {page} -> frame {frame}")
        outcome = "TLB miss (page table hit)"
    # Step 4: remember this translation in the TLB (evict oldest if full).
    if len(tlb) >= TLB_SIZE:
        oldest = next(iter(tlb))
        del tlb[oldest]
        print(f"    TLB full: evicted page {oldest}")
    tlb[page] = frame
    physical = frame * PAGE_SIZE + offset
    print(f"    Physical address = frame {frame} x {PAGE_SIZE} + {offset} = {physical}")
    return physical, outcome


if __name__ == "__main__":
    print("=== Virtual Memory: Paging + TLB (COA Unit 4) ===\n")
    print(f"Page size {PAGE_SIZE} bytes, {NUM_FRAMES} frames, TLB holds {TLB_SIZE} entries")
    print(f"Starting page table: {PAGE_TABLE}\n")
    tlb = {}              # the TLB starts empty
    trace = [0, 16, 32, 0, 48, 16, 64, 0]   # virtual addresses to translate
    results = {"TLB hit": 0, "TLB miss (page table hit)": 0, "PAGE FAULT": 0}
    for va in trace:
        physical, outcome = translate(va, tlb)
        results[outcome] += 1
        print(f"    -> physical {physical}  [{outcome}]\n")
    print(f"Summary: {results}")
    print(f"Final page table: {PAGE_TABLE}, TLB: {tlb}")
    print("\nKey idea: the TLB is a cache for translations - most accesses")
    print("hit it and never touch the page table. A page fault is slow")
    print("(disk access), which is why programs try to reuse nearby pages.")
