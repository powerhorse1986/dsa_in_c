# dsa_in_c

Major data structures and algorithms implemented from scratch in C11.

This is a learning project. The goal is to understand each structure at the level of memory: how it's laid out, what each operation really costs, and where the bugs hide. Each data structure is written against a header file that defines its behavior function by function: return values, error codes, edge cases, and invariants. The implementation is then tested against that contract with strict compiler warnings and runtime sanitizers.

Where it helps, APIs are modeled on Java's collections (`ArrayList`, `LinkedList`, `ArrayDeque`), and each C function notes its Java equivalent.

## Roadmap

### Linear structures

- [x] **Dynamic array (ArrayList)**: geometric growth, insert/remove with shifting, `reserve` / `shrink_to_fit`
- [x] **Doubly linked list**: head and tail pointers, O(1) at both ends, in-place reverse
- [x] **Queue (FIFO)**: circular buffer, O(1) enqueue/dequeue, unwrapping copy on growth
- [x] **Stack (LIFO)**
- [ ] Deque (double-ended queue)
- [x] **Singly linked list**

### Hashing

- [ ] Hash table with separate chaining
- [ ] Hash table with open addressing (linear probing)

### Trees

- [ ] Binary search tree
- [ ] Self-balancing BST (AVL or red-black)
- [ ] Binary heap / priority queue
- [ ] Trie

### Graphs

- [ ] Graph representations (adjacency list and matrix)
- [ ] Breadth-first and depth-first search
- [ ] Topological sort
- [ ] Shortest paths (Dijkstra, Bellman-Ford)
- [ ] Minimum spanning tree (Kruskal, Prim)
- [ ] Union-find (disjoint set)

### Algorithms

- [ ] Sorting: insertion, selection, merge, quick, heap, counting, radix
- [ ] Binary search and its variants
- [ ] String matching (KMP)
- [ ] Dynamic programming classics

## Repository layout

Each topic lives in its own folder, with a header (the specification) and an implementation:

```
dsa_in_c/
├── array/
│   ├── arraylist.h
│   └── arraylist.c
├── linkedlist/
│   ├── linkedlist.h
│   └── linkedlist.c
├── queue/
│   ├── queue.h
│   └── queue.c
└── README.md
```

Test programs and Makefiles will be added to each folder.

## Building and testing

Requires GCC or Clang on Linux. Each folder is a library with no `main()`. To try one, write a small program that includes its header, then compile the two together from inside that folder. For example, in `array/`:

```bash
gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined \
    -o demo demo.c arraylist.c
./demo
```

| Flag | Purpose |
|---|---|
| `-std=c11` | compile as standard C11 |
| `-Wall -Wextra` | enable a broad set of compiler warnings |
| `-g` | include debug information |
| `-fsanitize=address,undefined` | detect out-of-bounds access, use-after-free, leaks, and undefined behavior at runtime |

Code is only considered finished when the build has no warnings, all tests pass, and the sanitizers report nothing.

## Design conventions

- **Status codes, not exceptions.** Functions that can fail return `0` (`*_OK`) or a negative error code (`*_ERR_NOMEM`, `*_ERR_INDEX`, `*_ERR_EMPTY`).
- **Output parameters.** Values come back through an `out` pointer, so the return value is free for the status. For remove/pop/dequeue, `out` may be `NULL` if the caller doesn't need the value.
- **Failure leaves the structure unchanged.** Allocation goes through a temporary pointer, and the structure is only updated after success.
- **Invariants are written down.** Each header lists the conditions that must hold after every call (for example, `data == NULL` exactly when `cap == 0`), and the tests check them.
- **`const` on read-only parameters**, for example `al_get(const ArrayList *list, ...)`.
- **`size_t` for sizes and indices**, with care around unsigned underflow.
- **Overflow checks** before every `count * sizeof(element)` allocation.

## Lessons learned

### Memory
- `malloc` and `realloc` take sizes in **bytes**, so it's always `count * sizeof *ptr`.
- `sizeof ptr` is the size of the pointer; `sizeof *ptr` is the size of what it points to.
- `realloc` copies and frees the old block itself. After it succeeds, never touch the old pointer.
- Set pointers to `NULL` after freeing what they point to, or later code will use or free the memory a second time.

### Arrays and integers
- Arrays decay to pointers when passed to functions, so the length must always be passed separately.
- Unsigned types never go below zero: `size_t i >= 0` is always true, and `0 - 1` wraps to `SIZE_MAX`.
- Valid indices for get/set/remove are `0 … len-1` (`i >= len` is an error); for insert they're `0 … len` (`i > len` is an error).

### Linked structures
- Every insert and remove must update links in both directions, plus `head` and `tail` at the ends.
- Keep the new node and the walking pointer in separate variables.
- Save `next` before freeing a node.
- Swapping two values needs a temporary; watch for two names referring to the same node.

### Circular buffers
- Positions depend on `cap`, so growth must rearrange elements into queue order, not just `realloc`.
- Check for empty before computing `% cap`, which is division by zero when `cap == 0`.

### C idioms
- Put the guard first in `&&` conditions (`curr != NULL && curr->value ...`), so short-circuiting protects the dereference.
- Compare status codes against named constants (`rc != AL_OK`), not `!rc`.
- Write each piece of logic once and reuse it (`ll_clear` calls `ll_free`; `contains` calls `index_of`).

## License

MIT
