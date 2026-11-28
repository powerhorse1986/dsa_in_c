/*
 * linkedlist.h - a Java-style LinkedList of doubles in C.
 *
 * YOUR TASK: implement every function below in linkedlist.c.
 *
 * Design (same as java.util.LinkedList): a DOUBLY linked list with
 * pointers to both ends, so adding/removing at either end is O(1).
 *
 *      head                                       tail
 *       |                                           |
 *       v                                           v
 *   +--------+     +--------+     +--------+     +--------+
 *   | prev=0 |<----| prev   |<----| prev   |<----| prev   |
 *   | 3.0    |     | 5.0    |     | 7.0    |     | 9.0    |
 *   | next   |---->| next   |---->| next   |---->| next=0 |
 *   +--------+     +--------+     +--------+     +--------+
 *
 * Requirements:
 *   - Each element lives in its own malloc'd Node. Every node you malloc
 *     must eventually be freed: no leaks.
 *   - Invariants (must hold after every function returns):
 *       * len == number of nodes reachable from head
 *       * empty list   <=>  head == NULL  <=>  tail == NULL  <=>  len == 0
 *       * head->prev == NULL and tail->next == NULL
 *       * for every node n: n->next->prev == n (when n->next exists)
 *   - Every function that can fail returns LL_OK (0) or a negative LL_ERR_* code.
 *     On failure the list must be left exactly as it was.
 *   - Indices are 0-based. Out-of-range indices are errors, never undefined behavior.
 *
 * Test with:
 *   gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -o test_ll test_ll.c linkedlist.c
 */
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stddef.h>

enum {
	LL_OK = 0,
	LL_ERR_NOMEM = -1, // malloc failed
	LL_ERR_INDEX = -2, // out of boundary
	LL_ERR_EMPTY = -3, // empty list
};

typedef struct Node {
	double value;
	struct Node *prev;
	struct Node *next;
} Node;

typedef struct {
	Node *head; // first node, NULL if empty
	Node *tail; // last node, NULL if empty
	size_t len; // number of nodes
} LinkedList;

/* new LinkedList<>()
 * Make an empty list. Allocates nothing. Cannot fail. */
void ll_init(LinkedList *list);

/* Free every node and leave the list empty and reusable (as after ll_init).
 * Safe to call twice. */
void ll_free(LinkedList *list);

/* clear(): same effect as ll_free for a linked list (there is no buffer to keep).
 * Free all nodes; list is empty and reusable. */
void ll_clear(LinkedList *list);

/* ----------- Size ---------- */

size_t ll_size(const LinkedList *list);

/* isEmpty(): 1 if empty, 0 otherwise. */
int ll_is_empty(const LinkedList *list);


/* ----------- Adding ------------ */

/* addFirst(v): insert at the front.
 * Return LL_OK or LL_ERR_NOMEM. */
int ll_add_first(LinkedList *list, double value);

/* addLast(v): append at the end.
 * Return LL_OK or LL_ERR_NOMEM. */
int ll_add_last(LinkedList *list, double value);

/* add(i, v): insert so the new element ends up at index i.
 * i == 0 is addFirst, i == size is addLast.
 * Returns LL_OK, LL_ERR_INDEX (i > size), or LL_ERR_NOMEM. */
int ll_insert(LinkedList *list, size_t i, double value);


/* --------- Reading ---------- */

/* getFirst() / getLast(): store the first/last value in *out.
 * Returns LL_OK or LL_ERR_EMPTY (then *out is untouched). */
int ll_get_first(const LinkedList *list, double *out);
int ll_get_last(const LinkedList *list, double *out);

/* get(i): store element i in *out. O(n): you must walk the nodes.
 * Returns LL_OK or LL_ERR_INDEX (i >= size; *out untouched). */
int ll_get(const LinkedList *list, size_t i, double *out);

/* set(i, v): replace element i.
 * Returns LL_OK or LL_ERR_INDEX. */
int ll_set(LinkedList *list, size_t i, double value);

/* ---------- Removing: O(1) at the ends ---------- */

/* removeFirst() / removeLast(): unlink and free the node.
 * If out is not NULL, store the removed value in *out.
 * Returns LL_OK or LL_ERR_EMPTY. */
int ll_remove_first(LinkedList *list, double *out);
int ll_remove_last(LinkedList *list, double *out);

/* remove(i): unlink and free node i.
 * If out is not NULL, store the removed value in *out.
 * Returns LL_OK or LL_ERR_INDEX (i >= size). */
int ll_remove_at(LinkedList *list, size_t i, double *out);

/* ---------- Search ---------- */

/* indexOf(v): index of the first node whose value == v, or -1 if absent. */
long ll_index_of(const LinkedList *list, double value);

/* contains(v): 1 if present, 0 otherwise. */
int ll_contains(const LinkedList *list, double value);

/* Reverse the list in place, by relinking nodes (no new allocations).
 * Cannot fail. */
void ll_reverse(LinkedList *list);

#endif
