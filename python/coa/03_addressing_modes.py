"""
03 - Addressing Modes (COA Unit 1)
====================================
What is this?  A tiny simulated memory and CPU that show how each
addressing mode finds its operand: immediate, direct, indirect, register,
register-indirect, indexed and relative.
Why it matters: AKTU Unit 1 - the addressing mode is part of every
instruction; exams ask you to find the effective address for each mode.
How it works: A small memory (list of numbers) and a few registers hold
values. Each mode is one small function that computes the effective
address (EA) and fetches the value from there.
"""

# --- A tiny computer: 16 memory cells and 3 registers ---
MEMORY = [10, 20, 30, 40, 50, 60, 70, 80,
          90, 100, 110, 120, 130, 140, 150, 160]
REGISTERS = {"R1": 5, "R2": 3, "PC": 4}   # PC = Program Counter (address 4)


def immediate(value):
    """Immediate: the operand IS the number written in the instruction.
    No memory access at all. Example: LOAD #42  ->  value is 42."""
    return value, "no memory access (value is in the instruction)"


def direct(address):
    """Direct: the instruction gives the memory address itself.
    Example: LOAD 6  ->  value = MEMORY[6]."""
    return MEMORY[address], f"EA = {address}, value = MEMORY[{address}]"


def indirect(address):
    """Indirect: the instruction gives an address, and THAT cell holds
    the real address. Example: LOAD (6) with MEMORY[6]=70 -> wrong on
    purpose below; here MEMORY[2]=30 is out of range, so we use address 1
    whose content 20 is also out of range - see demo for a valid case."""
    pointer = MEMORY[address]            # first fetch: get the pointer
    # Keep the demo inside our 16-cell memory: pointer must be a valid cell.
    real_address = pointer % len(MEMORY)
    return MEMORY[real_address], \
        f"EA = MEMORY[{address}] = {pointer} -> {real_address}, " \
        f"value = MEMORY[{real_address}]"


def register(name):
    """Register: the operand lives in a CPU register - fastest of all.
    Example: LOAD R1  ->  value = REGISTERS['R1']."""
    return REGISTERS[name], f"EA = register {name} (no memory access)"


def register_indirect(name):
    """Register-indirect: a register holds the memory address.
    Example: LOAD (R1) with R1=5  ->  value = MEMORY[5]."""
    address = REGISTERS[name]
    return MEMORY[address], f"EA = {name} = {address}, value = MEMORY[{address}]"


def indexed(base_address, index_register):
    """Indexed: EA = base address + index register. Used for arrays:
    the base points at the array start, the register is the position.
    Example: LOAD 10(R2) with R2=3  ->  EA = 13."""
    address = base_address + REGISTERS[index_register]
    return MEMORY[address], \
        f"EA = {base_address} + {index_register}({REGISTERS[index_register]}) " \
        f"= {address}, value = MEMORY[{address}]"


def relative(offset):
    """Relative (PC-relative): EA = PC + offset. Used for jumps/branches.
    Example: JUMP +3 with PC=4  ->  EA = 7."""
    address = REGISTERS["PC"] + offset
    return MEMORY[address], \
        f"EA = PC({REGISTERS['PC']}) + {offset} = {address}, " \
        f"value = MEMORY[{address}]"


def show(name, result):
    """Print one mode's result in a tidy line."""
    value, explanation = result
    print(f"  {name:<18}: value = {value:<4} | {explanation}")


if __name__ == "__main__":
    print("=== Addressing Modes (COA Unit 1) ===\n")
    print(f"Memory: {MEMORY}")
    print(f"Registers: {REGISTERS}\n")
    print("Each mode finds the same kind of thing - the operand - differently:")
    show("Immediate #42", immediate(42))
    show("Direct 6", direct(6))
    show("Indirect 1", indirect(1))
    show("Register R1", register("R1"))
    show("Register-indirect (R1)", register_indirect("R1"))
    show("Indexed 10(R2)", indexed(10, "R2"))
    show("Relative +3", relative(3))
    print("\nSummary: immediate = value in instruction; direct = address in")
    print("instruction; indirect = address of the address; register = in CPU;")
    print("indexed = base + index (arrays); relative = PC + offset (branches).")
