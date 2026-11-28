#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

/* ------ Lifecycle ------ */

void q_init(Queue *q) {
	q->data = NULL;
	q->head = 0;
	q->len = 0;
	q->cap = 0;
}

void q_free(Queue *q) {
	free(q->data);
	q_init(q);
}

/* ------ Size ------ */

size_t q_size(const Queue *q) {
	return q->len;
}

int  q_is_empty(const Queue *q) {
	return q->len == 0;
}

int q_is_full(const Queue *q) {
	return q->len == q->cap;
}

/* ------ Core operations ------ */

int q_enqueue(Queue *q, double value) {
	if (q_is_empty(q) && q->cap == 0) {
		double *tmp_data = malloc(8 * sizeof *tmp_data);

		if (!tmp_data) return Q_ERR_NOMEM;

		q->data = tmp_data;
		q->cap = 8;
	}

	if (q_is_full(q)) {
		if (2 * q->cap > SIZE_MAX / sizeof *q->data) return Q_ERR_NOMEM;
		
		double *tmp_data = malloc(2 * q->cap * sizeof *tmp_data);

		if (!tmp_data) return Q_ERR_NOMEM;

		for (size_t idx = 0; idx < q->len; idx++) {
			tmp_data[idx] = q->data[(q->head + idx) % q->cap];
		}
		tmp_data[q->len] = value;
		free(q->data);
		q->data = tmp_data;
		q->cap = 2 * q->cap;
		q->head = 0;
		q->len++;
		return Q_OK;
	}


	q->data[(q->head + q->len) % q->cap] = value;
	q->len++;

	return Q_OK;
}

int q_dequeue(Queue *q, double *out) {
	if (q_is_empty(q)) return Q_ERR_EMPTY;

	if (out != NULL) {
		*out = q->data[q->head];
	}
	q->head = (q->head + 1) % q->cap;
	q->len--;

	return Q_OK;
}

int q_peek(const Queue *q, double *out) {
	if (q_is_empty(q)) return Q_ERR_EMPTY;

	if (out != NULL) {
		*out = q->data[q->head];
	}

	return Q_OK;
}

int q_get(const Queue *q, size_t i, double *out) {
	if (i >= q->len) return Q_ERR_INDEX;

	if (out != NULL) *out = q->data[(q->head + i) % q->cap];

	return Q_OK;
}

void q_clear(Queue *q) {
	q->len = 0;
	q->head = 0;
}