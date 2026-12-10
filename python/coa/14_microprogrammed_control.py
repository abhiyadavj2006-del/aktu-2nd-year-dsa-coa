"""
14 - Microprogrammed Control (COA Unit 3)
===========================================
What is this?  A small control store that runs micro-operations: the
horizontal version (one bit per control signal - wide but fast) versus
the vertical version (a short code that is decoded - narrow but slower).
Why it matters: AKTU Unit 3 - hardwired vs microprogrammed control, and
horizontal vs vertical microprogramming, are classic exam comparisons.
How it works: Each microinstruction is a set of tiny steps (e.g. "PC -> MAR",
"Memory -> MDR"). The control unit fetches one microinstruction at a time
from the control store and turns its signals on. We run the same small
program both ways and count the bits used.
"""

# Control signals a CPU needs for a simple fetch: each one is a wire that
# is either ON (1) or OFF (0) during a micro-step.
SIGNALS = ["PC->MAR", "MEM->MDR", "MDR->IR", "PC+1->PC", "IR->MAR", "ALU-ADD"]

# The microprogram for fetching and executing "ADD": 4 micro-steps.
# Horizontal: each step lists exactly which signals are ON (a wide word).
HORIZONTAL = [
    {"PC->MAR", "PC+1->PC"},        # step 1: send PC to memory address, bump PC
    {"MEM->MDR"},                   # step 2: read the instruction into MDR
    {"MDR->IR"},                    # step 3: move it into the instruction register
    {"ALU-ADD"},                    # step 4: the ALU adds (execute step)
]

# Vertical: each step is a short code; a decoder turns the code into signals.
# (Same 4 steps, but stored as small numbers instead of wide bit patterns.)
VERTICAL_CODES = [0b0001, 0b0010, 0b0100, 0b1000]   # one code per step
VERTICAL_DECODE = {
    0b0001: {"PC->MAR", "PC+1->PC"},
    0b0010: {"MEM->MDR"},
    0b0100: {"MDR->IR"},
    0b1000: {"ALU-ADD"},
}


def run_horizontal():
    """Run the microprogram in horizontal form: the word itself IS the
    set of signals - no decoding needed, so it is fast, but the word is
    as wide as the number of signals (here 6 bits)."""
    print("  HORIZONTAL microprogram (one bit per signal, word = 6 bits):")
    for i, signals in enumerate(HORIZONTAL, 1):
        word = "".join("1" if s in signals else "0" for s in SIGNALS)
        print(f"    step {i}: word {word}  -> signals ON: {sorted(signals)}")
    return len(SIGNALS) * len(HORIZONTAL)   # total bits stored


def run_vertical():
    """Run the same microprogram in vertical form: each step is a short
    code (here 4 bits can name up to 16 different steps), and a decoder
    turns the code into signals. Narrower to store, but decoding costs time."""
    print("  VERTICAL microprogram (short code + decoder, word = 4 bits):")
    for i, code in enumerate(VERTICAL_CODES, 1):
        signals = VERTICAL_DECODE[code]
        print(f"    step {i}: code {format(code, '04b')} -> decoder -> "
              f"signals ON: {sorted(signals)}")
    return 4 * len(VERTICAL_CODES)          # total bits stored


if __name__ == "__main__":
    print("=== Microprogrammed Control: Horizontal vs Vertical (COA Unit 3) ===\n")
    print(f"Control signals available: {SIGNALS}\n")
    h_bits = run_horizontal()
    print(f"    Total control-store bits: {h_bits} "
          f"({len(SIGNALS)} bits x {len(HORIZONTAL)} steps)\n")
    v_bits = run_vertical()
    print(f"    Total control-store bits: {v_bits} "
          f"(4 bits x {len(VERTICAL_CODES)} steps)\n")
    print("Comparison:")
    print(f"  Horizontal: {h_bits} bits, no decoder, faster, but wider store.")
    print(f"  Vertical  : {v_bits} bits, needs a decoder, slower, but narrower store.")
    print("Key idea: horizontal = speed (signals straight from the word);")
    print("vertical = size (short codes, decoded on the fly). Real CPUs")
    print("often mix the two. Hardwired control, by contrast, uses fixed")
    print("logic gates instead of a stored microprogram at all.")
