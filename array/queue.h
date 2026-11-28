/*
 * queue.h - an array-based queue of doubles in C (FIFO: first in, first out).
 *
 * YOUR TASK: implement every function below in queue.c.
 *
 * Design: a CIRCULAR BUFFER (ring buffer). Elements are added at the back
 * and removed from the front. Instead of shifting elements left on every
 * dequeue, we move a `head` index forward and let the positions wrap
 * around the end of the array back to index 0.
 *
 *   cap = 8, head = 5, len = 5   (the queue holds 10 20 30 40 50, front first)
 *
 *      index:   0    1    2    3    4    5    6    7
 *      data:  [ 40 ][ 50 ][  ? ][  ? ][  ? ][ 10 ][ 20 ][ 30 ]
 *                         ^                  ^
 *                       back               head (front)
 *
 *   front element:  data[head]
 *   k-th element:   data[(head + k) % cap]          for 0 <= k < len
 *   next free slot: data[(head + len) % cap]        (where enqueue writes)
 *
 *   enqueue(v): write at (head + len) % cap, then len++
 *   dequeue():  read data[head], head = (head + 1) % cap, len--
 *
 * Requirements:
 *   - enqueue and dequeue are O(1) (enqueue amortized: see growth below).
 *     Dequeue must NEVER shift elements.
 *   - When full (len == cap), grow the buffer (double it). CAREFUL: after
 *     realloc, the elements may be wrapped around the end of the old buffer.
 *     You must rearrange them so the queue order is preserved in the new,
 *     larger buffer. (Simplest approach: malloc a new buffer and copy the
 *     elements in queue order to indices 0..len-1, then set head = 0.)
 *   - Invariants: len <= cap; head < cap whenever cap > 0;
 *     data == NULL exactly when cap == 0.
 *   - No leaks; on allocation failure the queue is left exactly as it was.
 *   - Every function that can fail returns Q_OK (0) or a negative Q_ERR_* code.
 *
 * Java equivalent: java.util.ArrayDeque used as a queue (offer/poll/peek),
 * which is implemented exactly this way.
 *
 * Test with:
 *   gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -o test_q test_q.c queue.c
 */

#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

enum {
	Q_OK = 0,
	Q_ERR_NOMEM = -1,
	Q_ERR_EMPTY = -2,
	Q_ERR_INDEX = -3,
};

typedef struct {
	double *data; /* heap buffer; NULL when nothing is allocated
	size_t head;  /* index of the front element(meaningful if size > 0)
	size_t len;   /* number of elements in the queue
	size_t cap;   /* number of slots allocated
} Queue;

/* -------- Lifecycle ------- */

/* Make an empty queue. Allocates nothing. Cannot fail. */
void q_init(Queue *q);

/* Free the buffer and leave the queue empty and reusable (as after q_init).
 * Safe to call twice. */
void q_free(Queue *q);

/* ---------- Core operations ---------- */

/* enqueue(v) / offer(v): add v at the back, growing the buffer if full.
 * Returns Q_OK or Q_ERR_NOMEM. */
int q_enqueue(Queue *q, double value);

/* dequeue() / poll(): remove the front element.
 * If out is not NULL, store the removed value in *out.
 * Returns Q_OK or Q_ERR_EMPTY. */
int q_dequeue(Queue *q, double *out);

/* peek(): store the front element in *out WITHOUT removing it.
 * Returns Q_OK or Q_ERR_EMPTY (then *out is untouched). */
int q_peek(const Queue *q, double *out);

/* Store the k-th element from the front (k = 0 is the front) in *out,
 * without removing it. Useful for printing and testing.
 * Returns Q_OK or Q_ERR_INDEX (k >= size; *out untouched). */
int q_get(const Queue *q, size_t k, double *out);

/* Remove all elements but keep the buffer for reuse. */
void q_clear(Queue *q);

#endif

