# Day 1 — Fixed-Capacity Integer Ring Buffer

## Build and test

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

## Representation

- `head` is the index of the next value to read.
- `tail` is the index of the next slot to write.
- `size` is the number of values currently stored.

The buffer has these invariants:

```c
size <= INT_RING_CAPACITY
head < INT_RING_CAPACITY
tail < INT_RING_CAPACITY
```

## Questions

1. **Why are `head` and `tail` insufficient by themselves to distinguish a full buffer from an empty buffer?**

   Because, `head == tail` can mean that the buffer is empty or that it has wrapped and is full. Therefore, `size` or `INT_RING_CAPACITY` is needed to distinguish the two states.

2. **What does each field represent immediately before and after a successful pop?**

   Immediately before the pop, `head` identifies the oldest stored value, `tail` identifies the next slot to write, and `size` is the number of stored values. After the pop, `head` advances (and wraps at the capacity), `tail` is unchanged, and `size` decreases by one.

3. **Why is writing to `data[INT_RING_CAPACITY]` invalid even though the address is one position past the array?**

   Array indices run from zero through `INT_RING_CAPACITY - 1`. `data[INT_RING_CAPACITY]` is outside the array (data[8] in this case) and is therefore out of bounds, even though it is just one element-past-the-end address.

4. **Which invariants must be true after every public function returns?**

   `0 <= size <= INT_RING_CAPACITY`, `head < INT_RING_CAPACITY`, and `tail < INT_RING_CAPACITY`. The valid stored values must occupy `size` consecutive indices starting at `head`, with indices wrapped at `INT_RING_CAPACITY`.

5. **What is the time complexity of `push`, `pop`, and `peek`?**

   Each operation is O(1).

   push: checks size, writes one position, and updates two fields.
   pop: checks size, reads one position, and updates two fields.
   peek: checks size and reads one position.