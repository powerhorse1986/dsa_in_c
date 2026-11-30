/*
 * circarray.h - a growable circular array of doubles in C.
 *
 * YOUR TASK: implement every function below in circarray.c.
 *
 * A circular array supports O(1) add/remove at BOTH ends plus O(1)
 * random access by index. (Used this way it is a deque, the structure
 * behind java.util.ArrayDeque.)
 *
 * Layout: an ordinary heap array whose ends are treated as joined.
 *
 *   cap = 8, head = 6, len = 4        logical sequence: A B C D
 *
 *      physical:   0    1    2    3    4    5    6    7
 *      data:     [ C ][ D ][   ][   ][   ][   ][ A ][ B ]
 *                                               ^
 *                                              head
 *
 * LOGICAL index k (0 = front) maps to PHYSICAL index (head + k) % cap.
 * Callers only ever see logical indices; physical ones stay inside circarray.c.
 *
 *   front:              head
 *   k-th element:       (head + k) % cap
 *   back:               (head + len - 1) % cap
 *   next slot at back:  (head + len) % cap
 *   slot before front:  (head + cap - 1) % cap     <- NOT head - 1 (unsigned!)
 *
 * Requirements:
 *   - push/pop at either end and get/set are O(1) (push amortized).
 *     Nothing ever shifts.
 *   - Capacity is always 0 or a power of two (start at 8, double when full).
 *     This allows the optional fast indexing: (head + k) & (cap - 1).
 *   - Growth must preserve logical order even when the elements wrap around
 *     the end of the buffer (unwrap into a new buffer, then head = 0).
 *   - Invariants: len <= cap; head < cap whenever cap > 0;
 *     data == NULL exactly when cap == 0.
 *   - No leaks; on allocation failure the array is left exactly as it was.
 *   - Every function that can fail returns CA_OK (0) or a negative CA_ERR_* code.
 *   - Never compute % cap or & (cap - 1) when cap == 0.
 *
 * Test with:
 *   gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -o test_ca test_ca.c circarray.c
 */

#ifndef CIRCARRAY_H
#define CIRCARRAY_H

#include <stddef.h>

enum {
	CA_OK = 0,
	CA_ERR_NOMEM = -1, /* allocation failed */
	CA_ERR_INDEX = -2, /* index out of range */
	CA_ERR_EMPTY = -3, /* pop/peek at an empty array */
};

typedef struct {
	double *data; /* heap buffer; NULL when nothing is allocated */
	size_t head;  /* phsical indedx of logical element */
	size_t len;   /* number of elements */
	size_t cap;   /* number of slots allocated */
} CircArray;

/* ------ Lifecycle ------ */

/* Make an empty array. Allocates nothing. Cannot fail. */
void ca_init(CircArray *a);

/* Free the buffer; leave the array empty and reusable (as after ca_init).
 * Safe to call twice. */
void ca_free(CircArray *a);

/* Remove all elements but keep the buffer. */
void ca_clear(CircArray *a);


/* ------ Size ------ */

size_t ca_size(const CircArray *a);
int ca_is_empty(const CircArray *a);
static int ca_is_full(const CircArray *a);


/* ------ Ends ------ */

/* addLast(v): append at the back. Returns CA_OK or CA_ERR_NOMEM. */
static int ca_grow(CircArray *a);

/* addLast(v): append at the back. Returns CA_OK or CA_ERR_NOMEM. */
int ca_push_back(CircArray *a, double value);

/* addFirst(v): prepend at the front. Returns CA_OK or CA_ERR_NOMEM.
 * After this, the new value is logical element 0. */
int ca_push_front(CircArray *a, double value);

/* removeLast() / removeFirst(): remove an end element.
 * If out is not NULL, store the removed value in *out.
 * Returns CA_OK or CA_ERR_EMPTY. */
int ca_pop_back(CircArray *a, double *out);
int ca_pop_front(CircArray *a, double *out);

/* peekLast() / peekFirst(): read an end element without removing it.
 * Returns CA_OK or CA_ERR_EMPTY (*out untouched). */
int ca_peek_back(const CircArray *a, double *out);
int ca_peek_back(const CircArray *a, double *out);

/* ------ Random access ------ */

/* get(k): store logical element k in *out.
 * Returns CA_OK or CA_ERR_INDEX (k >= size; *out untouched). */
int ca_get(const CircArray *a, size_t k, double *out);

/* set(k, v): replace logical element k.
 * Returns CA_OK or CA_ERR_INDEX. */
int ca_set(CircArray *a, size_t k, double value);


/* ------ Bonus ------ */
/* Rotate left by r: the element at logical index r becomes the front.
 * e.g. [A B C D], r = 1  ->  [B C D A].   r may be >= size (use r % size).
 * When the array is full (len == cap) this is O(1): only head moves.
 * When it isn't, the unused slots sit in the way and elements must move.
 * Work out why before writing it. O(min(r, len - r)) moves is possible.
 * Cannot fail. No-op on an empty array. */
void ca_rotate_left(CircArray *a, size_t r);


#endif