#include "circarray.h"
#include <stdlib.h>
#include <stdio.h>

/* ------ Lifecycle ------ */

void ca_init(CircArray *a) {
	assert(a != NULL);
	a->data = NULL;
	a->head = 0;
	a->len = 0;
	a->cap = 0;
}

void ca_free(CircArray *a) {
	assert(a != NULL);
	free(a->data);
	ca_init(a);
}

void ca_clear(CircArray *a) {
	assert(a != NULL);
	a->head = 0;
	a->len = 0;
}

/* ------ Size ------ */

size_t ca_size(const CircArray *a) {
	assert(a != NULL);
	return a->len;
}

int ca_is_empty(const CircArray *a) {
	assert(a != NULL);
	return a->len == 0;
}

static int ca_is_full(const CircArray *a) {
	assert(a != NULL);
	return a->len == a->cap;
}


/* ------ Ends ------ */

int ca_push_back(CircArray *a, double value) {
	assert(a != NULL);

	if (a->data == NULL) {
		double *tmp = malloc(8 * sizeof *tmp);
		if (!tmp) return CA_ERR_NOMEM;

		a->data = tmp;
		a->cap = 8;
		a->data[(a->head + a->len) % a->cap] = value;
		a->len++;
		return CA_OK;
	}

	if (ca_is_full(a)) {
		if (2 * a->cap > SIZE_MAX / sizeof *a->data) return CA_ERR_NOMEM;
		size_t new_cap = 2 * a->cap;
		double *tmp = malloc(new_cap * sizeof *tmp);
		if (!tmp) return CA_ERR_NOMEM;

		for (size_t idx = 0; idx < a->len; idx++) {
			tmp[idx] = a->data[(a->head + idx) % a->cap];
		}

		tmp[a->len] = value;

		free(a->data);
		a->data = tmp;
		a->cap = new_cap;
		a->len++;
		a->head = 0;
		return CA_OK;
	}

	a->data[(a->head + a->len) % a->cap] = value;
	a->len++;
	return CA_OK;
}

int ca_push_front(CircArray *a, double value) {
	assert(a != NULL);

	if (a->data == NULL) {
		double *tmp = malloc(8 * sizeof *tmp);
		if (!tmp) return CA_ERR_NOMEM;

		a->data = tmp;
		a->cap = 8;
		a->data[(a->head + a->cap) % a->cap] = value;
		a->len++;
	} else if (ca_is_full(a)) {
		if (2 * a->cap > SIZE_MAX / sizeof *a->data) return CA_ERR_NOMEM;

		size_t new_cap = 2 * a->cap;
		double *tmp = malloc(new_cap * sizeof *tmp);
		if (!tmp) return CA_ERR_NOMEM;

		tmp[0] = value;

		for (size_t idx = 0; idx < a->len; idx++) {
			tmp[idx + 1] = a->data[(a->head + idx) % a->cap];
		}
		free(a->data);
		a->data = tmp;
		a->cap = new_cap;
		a->len++;
		a->head = 0;
	} else {
		a->head = (a->head + a->cap - 1) % a->cap;
		a->data[a->head] = value;
		a->len++;
	}

	return CA_OK;
}

int ca_pop_back(CircArray *a, double *out) {
	assert(a != NULL);

	if (ca_is_empty(a)) return CA_ERR_EMPTY;

	if (out != NULL) *out = a->data[(a->head + a->len - 1) % a->cap];

	a->len--;

	return CA_OK;
}

int ca_pop_front(CircArray *a, double *out) {
	assert(a != NULL);

	if (ca_is_empty(a)) return CA_ERR_EMPTY;

	if (out != NULL) *out = a->data[a->head];

	a->head = (a->head + 1) % a->cap;

	a->len--;
	return CA_OK;
}

int ca_peek_back(const CircArray *a, double *out) {
	assert(a != NULL);

	if (ca_is_empty(a)) return CA_ERR_EMPTY;

	if (out != NULL) *out = a->data[(a->head + a->len - 1) % a->cap];

	return CA_OK;
}

int ca_peek_front(const CircArray *a, double *out) {
	assert(a != NULL);

	if (ca_is_empty(a)) return CA_ERR_EMPTY;

	if (out != NULL) *out = a->data[a->head];

	return CA_OK;
}


/* ------ Random access ------ */

int ca_get(const CircArray *a, size_t k, double *out) {
	assert(a != NULL);

	if (k >= a->len) return CA_ERR_INDEX;

	if (out != NULL) *out = a->data[(a->head + k) % a-> cap];

	return CA_OK;
}

int ca_set(CircArray *a, size_t k, double value) {
	assert(a != NULL);

	if (k >= a->len) return CA_ERR_INDEX;

	a->data[(a->head + k) % a->cap] = value;

	return CA_OK;
}


/* ------ Bonus ------ */

void ca_rotate_left(CircArray *a, size_t r) {
	assert(a != NULL);

	if (ca_is_empty(a)) return;

	int test = (int)(a->head) - (int)(r);

	size_t new_head = (test >= 0) ? (test) : (test + a->cap);

	double *tmp = malloc(a->cap * sizeof *tmp);

	if (!tmp) return;

	for (size_t idx = 0; idx < a->len; idx++) {
		tmp[(new_head + idx) % a->cap] = a->data[(a->head + idx) % a->cap];
	}

	free(a->data);
	a->data = tmp;
	a->head = 0;
}

