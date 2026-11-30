/*
 * slist.h - a singly linked list of doubles in C.
 *
 * YOUR TASK: implement every function below in slist.c.
 *
 * Each node has ONE link, `next`. There is no `prev`, so you can only walk
 * forward. The list keeps both a head and a tail pointer:
 *
 *      head                                  tail
 *       |                                      |
 *       v                                      v
 *   +--------+     +--------+     +--------+     +--------+
 *   | 3.0    |     | 5.0    |     | 7.0    |     | 9.0    |
 *   | next   |---->| next   |---->| next   |---->| next=0 |
 *   +--------+     +--------+     +--------+     +--------+
 *
 * Costs (this is the point of the exercise):
 *   add_first, add_last, remove_first ........ O(1)
 *   remove_last ............................... O(n)   <- no prev: you must find
 *                                                         the node BEFORE the tail
 *   get / set / insert / remove_at ............ O(n)
 *
 * The core technique: to insert or remove at position i, you need the node
 * at position i - 1 (the predecessor), because that is the node whose `next`
 * must change.
 *
 * Requirements:
 *   - Each element is its own malloc'd Node; every node is eventually freed.
 *   - Invariants (must hold after every function returns):
 *       * len == number of nodes reachable from head
 *       * empty list  <=>  head == NULL  <=>  tail == NULL  <=>  len == 0
 *       * tail->next == NULL
 *       * tail is the last node reachable from head
 *   - Functions that can fail return SL_OK (0) or a negative SL_ERR_* code;
 *     on failure the list is left exactly as it was.
 *   - Indices are 0-based; out-of-range indices are errors.
 *   - Convention for this project: assert(list != NULL) at the top of each function.
 *
 * Test with:
 *   gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -o test_sl test_sl.c slist.c
 */

#ifndef SLIST_H
#define SLIST_H

#include <stddef.h>

enum {
	SL_OK = 0,
	SL_ERR_NOMEM = -1,  /* malloc failed */
	SL_ERR_INDEX = -2,  /* index out of range */
	SL_ERR_EMPTY = -3,  /* operation on empty list */
};

typedef struct SNode {
	double value;
	struct SNode *next;
} SNode;

typedef struct {
	SNode *head;
	SNode *tail;
	size_t len;
} SList;


/* ------ Lifecycle ------ */

/* Make an empty list. Allocates nothing. Cannot fail. */
void sl_init(SList *list);

/* Free every node; leave the list empty and reusable. Safe to call twice. */
void sl_free(SList *list);


/* ------ Size ------ */

size_t sl_size(const SList *list);
int sl_is_empty(const SList *list);


/* ------ Adding ------ */

/* Insert at the front. O(1). Returns SL_OK or SL_ERR_NOMEM. */
int sl_add_first(SList *list, double value);

/* Append at the end. O(1) thanks to tail. Returns SL_OK or SL_ERR_NOMEM. */
int sl_add_last(SList *list, double value);

/* Insert so the new element ends up at index i (i == size appends).
 * Returns SL_OK, SL_ERR_INDEX (i > size), or SL_ERR_NOMEM. */
int sl_insert(SList *list, size_t i, double value);


/* ------ Reading ------ */
/* Store the first / last value in *out.
 * Returns SL_OK or SL_ERR_EMPTY (*out untouched). */
int sl_get_first(const SList *list, double *out);
int sl_get_last(const SList *list, double *out);

/* Store element i in *out. Returns SL_OK or SL_ERR_INDEX (i >= size). */
int sl_get(const SList *list, size_t i, double *out);

/* Replace element i. Returns SL_OK or SL_ERR_INDEX. */
int sl_set(SList *list, size_t i, double value);


/* ------ Removing ------ */

/* Remove the first node. O(1). If out is not NULL, store its value.
 * Returns SL_OK or SL_ERR_EMPTY. */
int sl_remove_first(SList *list, double *out);

/* Remove the last node. O(n): walk to the node before tail.
 * If out is not NULL, store its value. Returns SL_OK or SL_ERR_EMPTY. */
int sl_remove_last(SList *list, double *out);

/* Remove node i. If out is not NULL, store its value.
 * Returns SL_OK or SL_ERR_INDEX (i >= size). */
int sl_remove_at(SList *list, size_t i, double *out);


/* ------ Search ------ */

/* Index of the first node whose value == v, or -1 if absent. */
long sl_index_of(const SList *list, double value);

/* 1 if present, 0 otherwise. */
int sl_contains(const SList *list, double value);

/* ------ Classic algorithm ------ */

/* Reverse the list in place by relinking (no allocation). Cannot fail.
 * Hint: three pointers -- prev, curr, next. */
void sl_reverse(SList *list);

/* Store the middle element in *out, in ONE pass, without using len.
 * For even sizes, return the second of the two middle elements
 * ([1 2 3 4] -> 3). Hint: a slow pointer and a fast pointer.
 * Returns SL_OK or SL_ERR_EMPTY. */
int sl_middle(const SList *list, double *out);


#endif