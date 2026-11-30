/*
 * stack.h - an array-based stack of doubles in C (LIFO: last in, first out).
 *
 * YOUR TASK: implement every function below in stack.c.
 *
 * Design: the stack is a growable array. The "top" of the stack is the
 * END of the array, so push and pop never shift anything:
 *
 *      index:   0     1     2     3     4  ...  cap-1
 *      data:  [ 10 ][ 20 ][ 30 ][  ? ][  ? ] ... [ ? ]
 *                          ^
 *                    top = data[len - 1]       len = 3
 *
 *   push(40) -> data[3] = 40, len = 4      O(1) amortized
 *   pop()    -> len = 3, return data[3]... O(1)
 *
 * Requirements:
 *   - The buffer grows automatically when full (double it), like the ArrayList.
 *     Push must be amortized O(1).
 *   - Invariants: len <= cap; data == NULL exactly when cap == 0.
 *   - No leaks; on allocation failure the stack is left exactly as it was.
 *   - Every function that can fail returns ST_OK (0) or a negative ST_ERR_* code.
 *
 * Java equivalent: java.util.ArrayDeque used as a stack (push/pop/peek).
 *
 * Test with:
 *   gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -o test_st test_st.c stack.c
 */

#ifndef STACK_H
#define STACK_H

#include <stddef.h>

enum {
	ST_OK = 0, 
	ST_ERR_NOMEM = -1, /* allocation failed. */
	ST_ERR_EMPTY = -2, /* pop/peek on empty stack. */
};

typedef struct {
	double *data; /* heap buffer; NULL when nothing is allocated */
	size_t len;   /* number of elements; the top is data[len - 1] */
	size_t cap;   /* number of slots allocated */
} Stack;


/* ------ Lifecycle ------ */

/* Make an empty stack. Allocates nothing. Cannot fail. */
void st_init(Stack *s);

/* Free the buffer and leave the stack empty and reusable (as after st_init).
 * Safe to call twice. */
void st_free(Stack *s);


/* ------ Size ------ */

/* Number of elements. */
size_t st_size(const Stack *s);

/* 1 if empty, 0 otherwise. */
int st_is_empty(const Stack *s);


/* ------ Core operations ------ */

/* push(v): put v on top, growing the buffer if full.
 * Returns ST_OK or ST_ERR_NOMEM. */
int st_push(Stack *s, double value);

/* pop(): remove the top element.
 * If out is not NULL, store the removed value in *out.
 * Returns ST_OK or ST_ERR_EMPTY. */
int st_pop(Stack *s, double *out);

/* peek(): store the top element in *out WITHOUT removing it.
 * Returns ST_OK or ST_ERR_EMPTY (then *out is untouched). */
int st_peek(const Stack *s, double *out);

/* Remove all elements but keep the buffer for reuse. */
void st_clear(Stack *s);

#endif