"""
15 - Tower of Hanoi (AKTU KCS-301 / BCS-301, Unit 2: Recursion)
------------------------------------------------------------------------------
WHAT:  Solve the Tower of Hanoi puzzle recursively: move a tower of
       disks from one peg to another, moving one disk at a time and
       never placing a bigger disk on a smaller one.
WHY IT MATTERS: The textbook example of recursion in the syllabus.
       It shows how a hard problem splits into two smaller copies of
       itself plus one easy move - the core pattern of all recursion.
HOW IT WORKS: To move n disks from source to destination using an
       auxiliary peg: (1) move the top n-1 disks to the auxiliary peg,
       (2) move the biggest disk straight to the destination,
       (3) move the n-1 disks from auxiliary to destination. The base
       case is n = 1: just move the single disk. Total moves: 2^n - 1.
"""

# 'moves' counts every disk move so we can check the 2^n - 1 formula.


def tower_of_hanoi(n, source, auxiliary, destination, moves):
    """Move n disks from 'source' to 'destination' using 'auxiliary'.
    Time: O(2^n) - the number of moves doubles with each extra disk."""
    if n == 1:
        # Base case: one disk, just move it. No recursion needed.
        print(f"  Move disk 1 from {source} to {destination}")
        moves[0] += 1
        return
    # Step 1: move the top n-1 disks out of the way, onto the auxiliary peg.
    tower_of_hanoi(n - 1, source, destination, auxiliary, moves)
    # Step 2: move the biggest disk (disk n) to its final peg.
    print(f"  Move disk {n} from {source} to {destination}")
    moves[0] += 1
    # Step 3: move the n-1 disks from the auxiliary peg onto the big disk.
    tower_of_hanoi(n - 1, auxiliary, source, destination, moves)


if __name__ == "__main__":
    print("=== Tower of Hanoi ===")
    for disks in [1, 2, 3, 4]:
        print(f"\n{disks} disk(s): A -> C using B")
        moves = [0]                       # a list so the function can update it
        tower_of_hanoi(disks, "A", "B", "C", moves)
        print(f"Total moves: {moves[0]}  (formula 2^{disks} - 1 = {2 ** disks - 1})")

    print("\nNotice: each extra disk DOUBLES the moves (plus 1).")
    print("That is why 64 disks would take 2^64 - 1 moves -")
    print("about 585 billion years at one move per second!")
