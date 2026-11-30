#include "slist.h"
#include <stdlib.h>

/* ------ Lifecycle ------ */

void sl_init(SList *list) {
	assert(list != NULL);

	list->head = NULL;
	list->tail = NULL;
	list->len = 0;
}

void sl_free(SList *list) {
	assert(list != NULL);

	while (list->head != list->tail) {
		SNode *curr = list->head;
		list->head = list->head->next;
		free(curr);
	}

	free(list->head);
	sl_init(list);
}


/* ------ Size ------ */

size_t sl_size(const SList *list) {
	assert(list != NULL);
	return list->len;
}

int sl_is_empty(const SList *list) {
	assert(list != NULL);
	return list->len == 0;
}


/* ------ Adding ------ */

static int sl_grow(SList *list, double value) {
	SNode *node = malloc(sizeof *node);

	if (!node) return SL_ERR_NOMEM;

	node->value = value;
	node->next = NULL;
	list->head = node;
	list->tail = node;
	list->len++;
	return SL_OK;
}

int sl_add_first(SList *list, double value) {
	assert(list != NULL);

	if (sl_is_empty(list)) return sl_grow(list, value);

	SNode *node = malloc(sizeof *node);

	if (!node) return SL_ERR_NOMEM;

	node->value = value;
	node->next = list->head;
	list->head = node;
	list->len++;
	return SL_OK;
}

int sl_add_last(SList *list, double value) {
	assert(list != NULL);

	if (sl_is_empty(list)) return sl_grow(list, value);

	SNode *node = malloc(sizeof *node);

	if (!node) return SL_ERR_NOMEM;

	node->value = value;
	node->next = NULL;
	list->tail->next = node;
	list->tail = node;
	list->len++;
	return SL_OK;
}

int sl_insert(SList *list, size_t i, double value) {
	assert(list != NULL);

	if (i == 0) return sl_add_first(list, value);

	if (i == list->len) return sl_add_last(list, value);

	if (i > list->len) return SL_ERR_INDEX;

	SNode *node = malloc(sizeof *node);

	if (!node) return SL_ERR_NOMEM;

	node->value = value;
	node->next = NULL;

	size_t counter = 0;
	SNode *curr = list->head;
	while (counter < i - 1) {
		curr = curr->next;
		counter++;
	}

	node->next = curr->next;
	curr->next = node;

	list->len++;

	return SL_OK;
}

/* ------ Reading ------ */

int sl_get_first(const SList *list, double *out) {
	assert(list != NULL);

	if (sl_is_empty(list)) return SL_ERR_EMPTY;

	if (out != NULL) *out = list->head->value;

	return SL_OK;
}

int sl_get_last(const SList *list, double *out) {
	assert(list != NULL);

	if (sl_is_empty(list)) return SL_ERR_EMPTY;

	if (out != NULL) *out = list->tail->value;

	return SL_OK;
}

int sl_get(const SList *list, size_t i, double *out) {
	assert(list != NULL);

	if (i >= list->len) return SL_ERR_INDEX;

	size_t counter = 0;

	SNode *curr = list->head;
	while (counter < i) {
		curr = curr->next;
		counter++;
	}

	if (out != NULL) *out = curr->value;

	return SL_OK;
}

int sl_set(SList *list, size_t i, double value) {
	assert(list != NULL);

	if (i >= list->len) return SL_ERR_INDEX;

	size_t counter = 0;

	SNode *curr = list->head;
	while (counter < i) {
		curr = curr->next;
		counter++;
	}

	curr->value = value;

	return SL_OK;
}


/* ------ Removing ------ */

int sl_remove_first(SList *list, double *out) {
	assert(list != NULL);

	if (sl_is_empty(list)) return SL_ERR_EMPTY;

	if (out != NULL) *out = list->head->value;

	if (list->head == list->tail) {
		free(list->head);
		sl_init(list);
		return SL_OK;
	}

	SNode *curr = list->head;
	curr = curr->next;
	free(list->head);
	list->head = curr;
	list->len--;

	return SL_OK;
}

int sl_remove_last(SList *list, double *out) {
	assert(list != NULL);

	if (sl_is_empty(list)) return SL_ERR_EMPTY;

	if (out != NULL) *out = list->tail->value;

	if (list->head == list->tail) {
		free(list->tail);
		sl_init(list);
		return SL_OK;
	}

	SNode *curr = list->head;
	while (curr->next != list->tail) {
		curr = curr->next;
	}
	free(list->tail);
	curr->next = NULL;
	list->tail = curr;
	list->len--;
	return SL_OK;
}

int sl_remove_at(SList *list, size_t i, double *out) {
	assert(list != NULL);

	if (i >= list->len) return SL_ERR_INDEX;

	if (i == 0) return sl_remove_first(list, out);

	if (i == list->len - 1) return sl_remove_last(list, out);

	SNode *curr = list->head;
	for (size_t idx = 0; idx < i - 1; idx++) {
		curr = curr->next;
	}

	SNode *next = curr->next;
	curr->next = curr->next->next;
	if (out != NULL) *out = next->value;
	free(next);
	list->len--;

	return SL_OK;
}


/* ------ Search ------ */

long sl_index_of(const SList *list, double value) {
	assert(list != NULL);

	if (sl_is_empty(list)) return -1L;

	SNode *curr = list->head;
	size_t idx = 0;

	while (curr != NULL) {
		if (value == curr->value) return idx;
		curr = curr->next;
		idx++;
	}

	return -1L;
}

int sl_contains(const SList *list, double value) {
	assert(list != NULL);

	if (sl_is_empty(list)) return 0;

	SNode *curr = list->head;
	size_t idx = 0;

	while (curr != NULL) {
		if (curr->value == value) return 1;
		curr = curr->next;
		idx++;
	}

	return 0;
}

/* ------ Classic algorithms ------ */

void sl_reverse(SList *list) {
	assert(list != NULL);

	if (sl_is_empty(list)) return;

	SNode *curr = list->head;
	SNode *next = curr->next;
	SNode *prev = NULL;

	while (next != NULL) {
		curr->next = prev;
		prev = curr;
		curr = next;
		next = next->next;
	}

	curr->next = prev;

	list->tail = list->head;
	list->head = curr;
}


int sl_middle(const SList *list, double *out) {
	assert(list != NULL);

	if (sl_is_empty(list)) return SL_ERR_EMPTY;

	SNode *fast = list->head;
	SNode *slow = list->head;

	while (fast != NULL && fast->next->next != NULL) {
		fast = fast->next->next;
		slow = slow->next;
	}

	if (out != NULL) *out = slow->value;

	return SL_OK;
}