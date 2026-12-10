"""
26. Hashing with Open Addressing (Linear Probing)
==================================================
What it is : A hash table that stores key-value pairs in a plain list (array).
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Hashing). Hashing is the fastest
    way to look up data -- on average O(1), much faster than searching a list.
How it works: A hash function turns a key into a slot number. If that slot is
    already taken (a "collision"), we simply walk forward to the next free
    slot -- this walking is called "linear probing".
Time complexity: Average O(1) for insert/search/delete; worst O(n) when the
    table is nearly full and many keys collide.
"""

# A slot that once held a key but was deleted. We cannot leave it truly empty,
# because a search would wrongly stop there. So we mark it as "deleted".
_DELETED = object()


class HashTable:
    """A small hash table using open addressing with linear probing."""

    def __init__(self, size=11):
        # The table is just a list of slots; every slot starts empty (None).
        # 11 is a prime number -- primes spread keys out more evenly.
        self.size = size
        self.table = [None] * size
        self.count = 0  # how many keys are stored right now

    def _hash(self, key):
        """Turn a key into a slot number between 0 and size-1.

        Python's built-in hash() works for strings and numbers, and the
        remainder (%) keeps the result inside the table.
        """
        return hash(key) % self.size

    def _probe(self, key):
        """Find the slot where `key` lives, or where it should go.

        Start at the hash slot, then step forward one slot at a time
        (wrapping around to 0 at the end) until we find the key, an empty
        slot, or we have checked every slot.
        Returns (index, found) -- found is True if the key is already there.
        """
        index = self._hash(key)
        first_deleted = None  # remember the first deleted slot we pass
        for _ in range(self.size):
            slot = self.table[index]
            if slot is None:
                # Empty slot: the key is not here. If we passed a deleted
                # slot earlier, that is the best place to insert instead.
                return (first_deleted if first_deleted is not None else index), False
            if slot is _DELETED:
                if first_deleted is None:
                    first_deleted = index
            elif slot[0] == key:
                return index, True
            index = (index + 1) % self.size  # step to the next slot
        # Table is completely full.
        return (first_deleted if first_deleted is not None else -1), False

    def insert(self, key, value):
        """Add a key-value pair, or update the value if the key exists."""
        if self.count >= self.size:
            print(f"Table is full! Cannot insert {key!r}.")
            return
        index, found = self._probe(key)
        if index == -1:
            print(f"Table is full! Cannot insert {key!r}.")
            return
        if not found:
            self.count += 1
        self.table[index] = (key, value)
        print(f"Inserted {key!r} -> {value!r} at slot {index}")

    def search(self, key):
        """Return the value for `key`, or None if the key is not present."""
        index, found = self._probe(key)
        if found:
            return self.table[index][1]
        return None

    def delete(self, key):
        """Remove `key` from the table. Returns True if something was deleted."""
        index, found = self._probe(key)
        if not found:
            print(f"Key {key!r} not found, nothing to delete.")
            return False
        # Mark the slot as deleted (not empty) so searches can walk past it.
        self.table[index] = _DELETED
        self.count -= 1
        print(f"Deleted {key!r} from slot {index}")
        return True

    def display(self):
        """Print every slot so we can see where the keys actually landed."""
        print("Hash table:")
        for i, slot in enumerate(self.table):
            if slot is None:
                print(f"  slot {i}: empty")
            elif slot is _DELETED:
                print(f"  slot {i}: <deleted>")
            else:
                print(f"  slot {i}: {slot[0]!r} -> {slot[1]!r}")


if __name__ == "__main__":
    ht = HashTable(size=11)

    # Insert some student roll numbers with their names.
    ht.insert(101, "Aarav")
    ht.insert(205, "Meera")
    ht.insert(112, "Rohan")
    ht.insert(318, "Sana")
    ht.insert(101, "Aarav (updated)")  # same key: value is updated
    print()
    ht.display()

    print()
    print("Search 205:", ht.search(205))
    print("Search 999:", ht.search(999), "(not present)")

    print()
    ht.delete(112)
    print("Search 112 after delete:", ht.search(112))
    print()
    ht.display()
