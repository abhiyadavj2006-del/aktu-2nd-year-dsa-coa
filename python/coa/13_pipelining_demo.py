"""
13 - Pipelining Demo (COA Unit 3)
===================================
What is this?  A 5-stage pipeline (IF, ID, EX, MEM, WB) that runs several
instructions at once - like an assembly line - and shows what happens
when one instruction needs a result that is not ready yet (a data hazard).
Why it matters: AKTU Unit 3 - pipelining is how modern CPUs get speed
without a faster clock, and hazards/stalls are the standard exam question.
How it works: Each clock cycle every instruction moves one stage forward.
If an instruction in ID needs a register that an earlier instruction has
not written back yet, the pipeline inserts a bubble (stall) for one cycle.
"""

# The 5 pipeline stages, in order. IF = fetch, ID = decode/read registers,
# EX = execute, MEM = memory access, WB = write the result back.
STAGES = ["IF", "ID", "EX", "MEM", "WB"]

# Each instruction: (name, register it writes, registers it reads).
# I2 reads R1, which I1 writes - that is a data hazard.
INSTRUCTIONS = [
    ("I1: ADD R1, R2, R3", "R1", ["R2", "R3"]),
    ("I2: SUB R4, R1, R5", "R4", ["R1", "R5"]),   # needs R1 from I1
    ("I3: AND R6, R7, R8", "R6", ["R7", "R8"]),
    ("I4: OR  R9, R4, R10", "R9", ["R4", "R10"]),  # needs R4 from I2
]


def run_pipeline(instructions):
    """Run the instructions through the pipeline, cycle by cycle.

    A simple rule is used: an instruction in ID stalls (waits) if the
    instruction ahead of it in EX has not finished writing its result.
    """
    # pipeline[i] = instruction currently in stage i (or None if empty).
    pipeline = [None] * len(STAGES)
    waiting = list(instructions)     # instructions not yet fetched
    cycle = 0
    stalls = 0
    done = []
    print(f"  {'Cycle':<7}" + "".join(f"{s:<22}" for s in STAGES))
    while waiting or any(pipeline):
        cycle += 1
        # --- Check for a data hazard: ID reads a register that EX writes.
        stall = False
        if pipeline[1] is not None and pipeline[2] is not None:
            _, _, reads = pipeline[1]   # instruction in ID: what it reads
            ex_writes = pipeline[2][1]  # instruction in EX: what it writes
            if ex_writes in reads:
                stall = True
        if stall:
            stalls += 1
        # --- Move instructions forward one stage (or hold them on a stall).
        new_pipeline = [None] * len(STAGES)
        if stall:
            # WB, MEM and EX move on; ID and IF stay where they are (bubble).
            new_pipeline[4] = pipeline[3]
            new_pipeline[3] = pipeline[2]
            new_pipeline[2] = None          # bubble in EX
            new_pipeline[1] = pipeline[1]   # ID waits
            new_pipeline[0] = pipeline[0]   # IF waits
        else:
            for i in range(len(STAGES) - 1, 0, -1):
                new_pipeline[i] = pipeline[i - 1]
            if waiting:
                new_pipeline[0] = waiting.pop(0)
        # An instruction leaving WB has finished.
        if pipeline[4] is not None:
            done.append(pipeline[4][0])
        pipeline = new_pipeline
        # --- Print this cycle's picture.
        row = "  " + f"{cycle:<6}"
        for slot in pipeline:
            row += f"{(slot[0] if slot else '.'):<22}"
        if stall:
            row += "  <-- STALL (data hazard: ID waits for EX)"
        print(row)
        if cycle > 20:      # safety net: never loop forever
            break
    return cycle, stalls, done


if __name__ == "__main__":
    print("=== 5-Stage Pipeline: IF ID EX MEM WB (COA Unit 3) ===\n")
    print("Instructions:")
    for name, writes, reads in INSTRUCTIONS:
        print(f"  {name}   (writes {writes}, reads {reads})")
    print("\nHazard: I2 needs R1, which I1 writes; I4 needs R4, which I2 writes.\n")
    cycles, stalls, done = run_pipeline(INSTRUCTIONS)
    print(f"\nFinished: {len(done)} instructions in {cycles} cycles "
          f"with {stalls} stall cycle(s).")
    print("Without pipelining: 4 instructions x 5 stages = 20 cycles.")
    print("With pipelining: far fewer - that is the whole point.")
    print("Key idea: a pipeline is an assembly line - several instructions")
    print("are in flight at once, but a data hazard forces a bubble,")
    print("because an instruction cannot use a result that is not ready yet.")
