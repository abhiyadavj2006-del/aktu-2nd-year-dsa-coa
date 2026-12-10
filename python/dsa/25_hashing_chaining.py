"""
25 - Hashing with Separate Chaining (AKTU KCS-301 / BCS-301, Unit 3: Hashing)
------------------------------------------------------------------------------
WHAT:  A hash table where each slot holds a CHAIN (a small list) of all
       keys that hash to that slot. Insert, search and delete, plus a
       demo of what a collision looks like.
WHY IT MATTERS: Hashing is how dictionaries, caches and databases find
       things in near-constant time. Chaining is the simplest way to
       handle collisions, and it is a named syllabus topic.
HOW IT WORKS: A hash function turns a key into a slot number, here
       simply key % table_size. Two different keys can land in the same
       slot - that is a COLLISION. With chaining, the slot just keeps a
       list of all its keys, so nothing is lost. Average time: O(1);
       worst case (everything in one chain): O(n).
"""

# A hash table = a list of buckets. Each bucket is a list of (key, value)
# pairs that all hashed to the same slot. That list is the "chain".


class HashTable:
    """A hash table using separate chaining. Keys are integers here,
    to keep the hash function easy to see."""

    def __init__(self, size=7):
        self.size = size               # number of buckets (prime is best)
        self.table = [[] for _ in range(size)]   # one empty chain per bucket

    def _hash(self, key):
        """The hash function: key modulo table size. O(1)."""
        return key % self.size

    def insert(self, key, value):
        """Insert (or update) a key. Average time: O(1)."""
        bucket = self._hash(key)
        chain = self.table[bucket]
        for i, (k, _) in enumerate(chain):
            if k == key:
                chain[i] = (key, value)   # key already there: update it
                print(f"Updated key {key} in bucket {bucket}.")
                return
        chain.append((key, value))
        if len(chain) > 1:
            print(f"Inserted ({key}: {value}) in bucket {bucket} "
                  f"- COLLISION! Chain is now {chain}.")
        else:
            print(f"Inserted ({key}: {value}) in bucket {bucket}.")

    def search(self, key):
        """Return the value for 'key', or None if absent. Average: O(1)."""
        bucket = self._hash(key)
        for k, value in self.table[bucket]:
            if k == key:
                return value
        return None

    def delete(self, key):
        """Delete 'key' from its chain. Average time: O(1)."""
        bucket = self._hash(key)
        chain = self.table[bucket]
        for i, (k, _) in enumerate(chain):
            if k == key:
                chain.pop(i)
                print(f"Deleted key {key} from bucket {bucket}.")
                return True
        print(f"Key {key} not found, nothing to delete.")
        return False

    def display(self):
        """Print every bucket and its chain."""
        print("Hash table (bucket: chain):")
        for i, chain in enumerate(self.table):
            print(f"  bucket {i}: {chain}")


if __name__ == "__main__":
    print("=== Hashing with Separate Chaining ===")
    print("Table size 7, hash function: key % 7")
    ht = HashTable(size=7)

    # 15 % 7 = 1, 22 % 7 = 1, 29 % 7 = 1: three keys, one bucket!
    # 8 % 7 = 1 too. This is a deliberate collision demo.
    for key, value in [(15, "Amit"), (22, "Bina"), (29, "Chetan"),
                       (8, "Deepa"), (3, "Esha"), (10, "Farhan")]:
        ht.insert(key, value)

    print()
    ht.display()

    print("\nSearching:")
    for key in [22, 8, 99]:
        value = ht.search(key)
        if value is not None:
            print(f"  Key {key} (bucket {key % 7}) -> '{value}'.")
        else:
            print(f"  Key {key} not found.")

    print("\nDeleting key 22 (middle of a chain):")
    ht.delete(22)
    ht.display()
    print("  Key 29 is still findable:", ht.search(29))
