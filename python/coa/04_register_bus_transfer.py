"""
04 - Register Transfer and Bus Transfer (COA Unit 1)
======================================================
What is this?  A simulation of data moving inside a CPU: register-to-
register transfer, memory read/write, and several registers sharing one
common bus (only one can use the bus at a time).
Why it matters: AKTU Unit 1 - register transfer language (RTL) and bus
organisation describe how every instruction actually moves data.
How it works: Registers are a dictionary of numbers; a bus is a shared
wire. Each transfer is one function that copies a value and prints what
happened, just like an RTL statement such as R2 <- R1.
"""

# --- The hardware: 4 registers, a small memory, and one shared bus ---
REGISTERS = {"R1": 25, "R2": 0, "R3": 0, "R4": 0}
MEMORY = {0: 100, 1: 200, 2: 300, 3: 400}
BUS = None          # the bus carries one value at a time (or nothing)
CLOCK = 0           # every transfer takes one clock cycle


def tick():
    """Move the clock forward by one cycle and return the new cycle number."""
    global CLOCK
    CLOCK += 1
    return CLOCK


def show_state(note=""):
    """Print the current contents of registers, memory and bus."""
    print(f"  [cycle {CLOCK}] {note}")
    print(f"      Registers: {REGISTERS}  |  Bus: {BUS}  |  Memory: {MEMORY}")


def register_to_register(source, destination):
    """Direct transfer: R_dest <- R_source. Needs one clock cycle.
    (In real hardware this uses a dedicated path, not the shared bus.)"""
    REGISTERS[destination] = REGISTERS[source]
    tick()
    show_state(f"{destination} <- {source}   (value {REGISTERS[destination]})")


def memory_read(address, destination):
    """Memory read: R_dest <- M[address]. The value travels via the bus."""
    global BUS
    BUS = MEMORY[address]            # step 1: memory puts the value on the bus
    tick()
    show_state(f"bus <- M[{address}]   (memory read)")
    REGISTERS[destination] = BUS     # step 2: register takes it off the bus
    BUS = None
    tick()
    show_state(f"{destination} <- bus   (value {REGISTERS[destination]})")


def memory_write(source, address):
    """Memory write: M[address] <- R_source. Again the value uses the bus."""
    global BUS
    BUS = REGISTERS[source]          # step 1: register puts value on the bus
    tick()
    show_state(f"bus <- {source}   (value {BUS})")
    MEMORY[address] = BUS            # step 2: memory stores it
    BUS = None
    tick()
    show_state(f"M[{address}] <- bus   (memory now holds {MEMORY[address]})")


def bus_transfer(source, destination):
    """Bus transfer: two registers share ONE bus, so the transfer takes
    two steps (put on bus, take off bus) and nothing else can use the
    bus in between. This is why a bus is a bottleneck."""
    global BUS
    BUS = REGISTERS[source]
    tick()
    show_state(f"bus <- {source}   (bus busy, value {BUS})")
    REGISTERS[destination] = BUS
    BUS = None
    tick()
    show_state(f"{destination} <- bus   (value {REGISTERS[destination]})")


if __name__ == "__main__":
    print("=== Register Transfer and Bus Transfer (COA Unit 1) ===\n")
    show_state("Starting state")
    print("\n1. Register-to-register transfer  R2 <- R1:")
    register_to_register("R1", "R2")
    print("\n2. Memory read  R3 <- M[1]:")
    memory_read(1, "R3")
    print("\n3. Bus transfer  R4 <- R1  (shared bus, one user at a time):")
    bus_transfer("R1", "R4")
    print("\n4. Memory write  M[2] <- R2:")
    memory_write("R2", 2)
    print(f"\nTotal clock cycles used: {CLOCK}")
    print("Key idea: every RTL statement (R2 <- R1, R3 <- M[1]) is a real")
    print("movement of bits, and the shared bus can carry only one value")
    print("at a time - so bus transfers cost extra cycles.")
