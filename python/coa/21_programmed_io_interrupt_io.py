"""
21 - Programmed I/O vs Interrupt-Initiated I/O (COA Unit 5)
=============================================================
What is this?  Transfer the same 10 bytes from a device twice - once
with programmed I/O (the CPU polls the device, asking "ready yet?"
again and again) and once with interrupt I/O (the CPU does other work
and the device interrupts it when ready) - then compare CPU cycles used.
Why it matters: AKTU Unit 5 - modes of data transfer are a core exam
topic; this shows WHY interrupts were invented.
How it works: Each byte takes some cycles to become ready. Programmed
I/O burns a cycle on every poll, even when the data is not ready.
Interrupt I/O lets the CPU do useful work while waiting and pays only
a small cost when the interrupt arrives.
"""

# How the demo is set up: 10 bytes to transfer, each byte becomes ready
# after 5 cycles, and one poll (checking the status) costs 1 cycle.
BYTES_TO_TRANSFER = 10
CYCLES_PER_BYTE_READY = 5
POLL_COST = 1
INTERRUPT_COST = 2      # saving registers + jumping to the handler
USEFUL_WORK_PER_WAIT = 4  # useful work the CPU does while waiting (interrupt mode)


def programmed_io():
    """Programmed I/O: the CPU sits in a loop, polling the status flag
    until the device is ready, then reads one byte. It cannot do
    anything else while it waits."""
    total_cycles = 0
    polls = 0
    print("  PROGRAMMED I/O (polling):")
    for byte_no in range(1, BYTES_TO_TRANSFER + 1):
        # Wait: poll once per cycle until the byte is ready.
        waited = 0
        while waited < CYCLES_PER_BYTE_READY:
            total_cycles += POLL_COST
            polls += 1
            waited += 1
        # Byte is ready: read it (1 cycle) and the CPU can move on.
        total_cycles += 1
        print(f"    byte {byte_no}: polled {CYCLES_PER_BYTE_READY} times, "
              f"then read it (total so far {total_cycles} cycles)")
    print(f"  Total cycles: {total_cycles}  (polls: {polls}, "
          f"useful work done while waiting: 0)")
    return total_cycles


def interrupt_io():
    """Interrupt I/O: the CPU starts the transfer, then does useful work.
    When a byte is ready, the device interrupts, the CPU spends a few
    cycles handling it, then goes back to its work."""
    total_cycles = 0
    useful_work = 0
    print("  INTERRUPT I/O (device interrupts when ready):")
    for byte_no in range(1, BYTES_TO_TRANSFER + 1):
        # While the byte gets ready, the CPU does useful work instead
        # of polling. (The clock still ticks - but the work is useful.)
        useful_work += USEFUL_WORK_PER_WAIT
        total_cycles += CYCLES_PER_BYTE_READY
        # The device interrupts: handle it, read the byte.
        total_cycles += INTERRUPT_COST + 1
        print(f"    byte {byte_no}: CPU did {USEFUL_WORK_PER_WAIT} cycles of "
              f"useful work, then interrupt + read "
              f"(total so far {total_cycles} cycles)")
    print(f"  Total cycles: {total_cycles}  (interrupts: {BYTES_TO_TRANSFER}, "
          f"useful work done while waiting: {useful_work} cycles)")
    return total_cycles


if __name__ == "__main__":
    print("=== Programmed I/O vs Interrupt-Initiated I/O (COA Unit 5) ===\n")
    print(f"Transferring {BYTES_TO_TRANSFER} bytes; each byte takes "
          f"{CYCLES_PER_BYTE_READY} cycles to become ready.\n")
    programmed = programmed_io()
    print()
    interrupt = interrupt_io()
    print(f"\nComparison (same {BYTES_TO_TRANSFER} bytes):")
    print(f"  Programmed I/O: {programmed} cycles, 0 cycles of useful work")
    print(f"  Interrupt I/O : {interrupt} cycles, "
          f"{BYTES_TO_TRANSFER * USEFUL_WORK_PER_WAIT} cycles of useful work")
    print("Key idea: polling wastes the CPU's time asking 'ready yet?' -")
    print("interrupts let the CPU work and only bother it when data is")
    print("actually there. For slow devices (keyboard, disk) the saving")
    print("is huge. DMA (file 22) goes one step further: the CPU is not")
    print("involved in the transfer at all.")
