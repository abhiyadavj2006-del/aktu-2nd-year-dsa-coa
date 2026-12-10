"""
12 - Instruction Cycle: Fetch, Decode, Execute (COA Unit 3)
=============================================================
What is this?  A tiny CPU that runs a small program one instruction at
a time: FETCH the instruction from memory, DECODE what it means, then
EXECUTE it - the basic cycle every processor repeats forever.
Why it matters: AKTU Unit 3 - the instruction cycle is the central idea
of how a CPU works; exams ask for fetch/decode/execute and micro-operations.
How it works: Memory holds instructions like ("LOAD", 5). The PC points
at the next instruction. Each cycle the CPU fetches it, works out the
operation, does it, and moves the PC on - until HALT.
"""

# --- The tiny instruction set (opcode, operand) ---
# LOAD n   : ACC = MEMORY[n]        (load a value into the accumulator)
# ADD n    : ACC = ACC + MEMORY[n]  (add a memory value to the accumulator)
# STORE n  : MEMORY[n] = ACC        (save the accumulator back to memory)
# HALT     : stop the CPU
PROGRAM = [
    ("LOAD", 10),    # ACC = MEMORY[10] = 25
    ("ADD", 11),     # ACC = ACC + MEMORY[11] = 25 + 17 = 42
    ("ADD", 12),     # ACC = ACC + MEMORY[12] = 42 + 8 = 50
    ("STORE", 13),   # MEMORY[13] = ACC = 50
    ("HALT", None),
]
MEMORY = {10: 25, 11: 17, 12: 8, 13: 0}   # data lives at addresses 10..13


def run_cpu():
    """Run the program, printing the fetch-decode-execute steps."""
    pc = 0              # Program Counter: address of the next instruction
    acc = 0             # Accumulator: the CPU's working register
    cycle = 0
    print(f"  Starting memory (data): {MEMORY}")
    while True:
        cycle += 1
        # --- FETCH: get the instruction at PC, then move PC to the next one.
        opcode, operand = PROGRAM[pc]
        print(f"\n  Cycle {cycle}: PC = {pc}")
        print(f"    FETCH   : instruction ({opcode}, {operand}) "
              f"fetched from address {pc}")
        pc += 1
        # --- DECODE: work out what the opcode means.
        print(f"    DECODE  : opcode '{opcode}' means ", end="")
        if opcode == "LOAD":
            print("load MEMORY[operand] into ACC")
        elif opcode == "ADD":
            print("add MEMORY[operand] to ACC")
        elif opcode == "STORE":
            print("store ACC into MEMORY[operand]")
        elif opcode == "HALT":
            print("stop the CPU")
        # --- EXECUTE: do the work.
        if opcode == "LOAD":
            acc = MEMORY[operand]
            print(f"    EXECUTE : ACC <- MEMORY[{operand}] = {acc}")
        elif opcode == "ADD":
            old = acc
            acc = acc + MEMORY[operand]
            print(f"    EXECUTE : ACC <- {old} + MEMORY[{operand}]"
                  f"({MEMORY[operand]}) = {acc}")
        elif opcode == "STORE":
            MEMORY[operand] = acc
            print(f"    EXECUTE : MEMORY[{operand}] <- ACC = {acc}")
        elif opcode == "HALT":
            print("    EXECUTE : HALT - CPU stops.")
            break
        print(f"    State   : ACC = {acc}, PC = {pc}")
    print(f"\n  Finished after {cycle} cycles. ACC = {acc}, MEMORY = {MEMORY}")
    return acc


if __name__ == "__main__":
    print("=== Fetch-Decode-Execute Cycle (COA Unit 3) ===\n")
    print("Program: LOAD 10, ADD 11, ADD 12, STORE 13, HALT")
    print("Meaning: add MEMORY[10] + MEMORY[11] + MEMORY[12], store at 13.\n")
    result = run_cpu()
    print(f"\nAnswer: 25 + 17 + 8 = {result}  (stored in MEMORY[13])")
    print("Key idea: the CPU never does anything clever - it just repeats")
    print("fetch, decode, execute, forever, one instruction at a time.")
