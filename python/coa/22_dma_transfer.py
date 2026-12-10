"""
22 - DMA Transfer (COA Unit 5)
================================
What is this?  Transfer a block of data from a device to memory with
DMA (Direct Memory Access) in two modes - cycle stealing and burst mode -
and compare them with the CPU doing the transfer itself.
Why it matters: AKTU Unit 5 - DMA is the fastest mode of data transfer
in the syllabus; exams ask for cycle stealing vs burst mode.
How it works: A DMA controller moves the data straight between device
and memory, without the CPU touching each byte. In cycle stealing it
borrows one bus cycle at a time (the CPU keeps working in between);
in burst mode it takes the whole bus until the block is done (fastest
transfer, but the CPU waits).
"""

# Demo setup: move 16 words from a device into memory.
WORDS = 16
CPU_TRANSFER_COST = 3   # cycles per word if the CPU moves it (fetch + store)
DMA_CYCLE_STEAL_COST = 1  # cycles per word for DMA (one bus cycle each)
DMA_SETUP_COST = 4      # cycles to program the DMA controller once


def cpu_transfer():
    """No DMA: the CPU copies every word itself. Simple, but the CPU
    does nothing else for the whole transfer."""
    cycles = WORDS * CPU_TRANSFER_COST
    print(f"  CPU transfer (no DMA): {WORDS} words x {CPU_TRANSFER_COST} "
          f"cycles = {cycles} cycles; CPU busy 100% of the time.")
    return cycles


def dma_cycle_stealing():
    """Cycle stealing: the DMA controller steals one bus cycle whenever
    the CPU is not using the bus. The transfer takes longer overall,
    but the CPU keeps working between stolen cycles."""
    transfer_cycles = WORDS * DMA_CYCLE_STEAL_COST
    total = DMA_SETUP_COST + transfer_cycles
    print(f"  DMA cycle stealing: setup {DMA_SETUP_COST} + "
          f"{WORDS} words x {DMA_CYCLE_STEAL_COST} = {total} cycles;")
    print(f"    CPU is free during the transfer and only loses one bus")
    print(f"    cycle per word (it keeps working in between).")
    return total


def dma_burst_mode():
    """Burst mode: the DMA controller takes the bus and moves the whole
    block without stopping. Fastest transfer, but the CPU is blocked
    until the burst finishes."""
    transfer_cycles = WORDS * DMA_CYCLE_STEAL_COST
    total = DMA_SETUP_COST + transfer_cycles
    print(f"  DMA burst mode: setup {DMA_SETUP_COST} + "
          f"{WORDS} words x {DMA_CYCLE_STEAL_COST} = {total} cycles;")
    print(f"    whole block moves in one go - fastest, but the CPU waits")
    print(f"    for the full {transfer_cycles} cycles of the burst.")
    return total


def show_data_movement():
    """Show the actual data moving, word by word, in burst mode."""
    device = list(range(100, 100 + WORDS))   # device holds 100..115
    memory = [0] * WORDS
    print(f"\n  Device data: {device}")
    for i, word in enumerate(device):
        memory[i] = word     # DMA copies device -> memory directly
    print(f"  Memory after DMA: {memory}")
    print(f"  Correct: {device == memory}")


if __name__ == "__main__":
    print("=== DMA Transfer: Cycle Stealing vs Burst Mode (COA Unit 5) ===\n")
    print(f"Moving a block of {WORDS} words from device to memory.\n")
    cpu = cpu_transfer()
    print()
    stealing = dma_cycle_stealing()
    print()
    burst = dma_burst_mode()
    show_data_movement()
    print(f"\nComparison ({WORDS} words): CPU {cpu} cycles, "
          f"DMA cycle-stealing {stealing}, DMA burst {burst}.")
    print("Key idea: DMA frees the CPU from copying byte by byte. Cycle")
    print("stealing shares the bus politely (good for the CPU), burst mode")
    print("takes the bus completely (good for the transfer). Big blocks")
    print("from disks use burst; small, frequent transfers use stealing.")
