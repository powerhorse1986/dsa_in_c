#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

/* ------ Lifecycle ------ */

void st_init(Stack *s) {
	assert(s != NULL);
	s->data = NULL;
	s->len = 0;
	s->cap = 0;
}

void st_free(Stack *s) {
	assert(s != NULL);
	free(s->data);
	st_init(s);
}


/* ------ Size ------ */

size_t st_size(const Stack *s) {
	assert(s != NULL);
	return s->len;
}

int st_is_empty(const Stack *s) {
	assert(s != NULL);

	return s->len == 0;
}

int st_is_full(const Stack *s) {
	assert(s != NULL);

	return s->len == s->cap;
}


/* ------ Core operations ------ */

int st_push(Stack *s, double value) {
	assert(s != NULL);

	if (st_is_empty(s) && s->cap == 0) {
		double *tmp = malloc(8 * sizeof *tmp);

		if (!tmp) return ST_ERR_NOMEM;

		s->data = tmp;
		s->data[s->len] = value;
		s->len++;
		s->cap = 8;
		return ST_OK;
	}

	if (st_is_full(s)) {
		if (2 * s->cap > SIZE_MAX / sizeof *s->data) return ST_ERR_NOMEM;

		double *tmp = malloc(2 * s->cap * sizeof *tmp);

		if (!tmp) return ST_ERR_NOMEM;

		for (size_t idx = 0; idx < s->len; idx++) {
			tmp[idx] = s->data[idx];
		}

		tmp[s->len] = value;

		s->cap *= 2;
		s->len++;
		free(s->data);
		s->data = tmp;
		return ST_OK;
	}

	s->data[s->len] = value;
	s->len++;
	return ST_OK;
}

int st_pop(Stack *s, double *out) {
	assert(s != NULL);

	if (st_is_empty(s)) return ST_ERR_EMPTY;

	if (out != NULL) *out = s->data[s->len - 1];
	s->len--;

	return ST_OK;
}

int st_peek(const Stack *s, double *out) {
	assert(s != NULL);

	if (st_is_empty(s)) return ST_ERR_EMPTY;

	if (out != NULL) *out = s->data[s->len - 1];

	return ST_OK;
}

void st_clear(Stack *s) {
	assert(s != NULL);

	s->len = 0;
}