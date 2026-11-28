#include "linkedlist.h"
#include <stdio.h>
#include <stdlib.h>

/* ------- Lifecycle ------- */
void ll_init(LinkedList *list) {
	list->head = NULL;
	list->tail = NULL;
	list->len = 0;
}

void ll_free(LinkedList *list) {
	if (ll_is_empty(list)) return;

	while (list->head != list->tail) {
		list->head = list->head->next;
		free(list->head->prev);
		list->head->prev = NULL;
 	}

 	free(list->head);
 	list->head = NULL;
 	list->tail = NULL;
 	list->len = 0;
}

void ll_clear(LinkedList *list) {
	ll_free(list);
}


/* ------- Size -------- */

size_t ll_size(const LinkedList *list) {
	return list->len;
}

int ll_is_empty(const LinkedList *list) {
	return list->len == 0;
}


/* --------- Adding ----------- */

int ll_add_first(LinkedList *list, double value) {
	Node *tmp_node = malloc(sizeof *tmp_node);

	if (!tmp_node) return LL_ERR_NOMEM;

	tmp_node->value = value;
	tmp_node->prev = NULL;
	tmp_node->next = NULL;

	if (ll_is_empty(list)) {
		list->head = tmp_node;
		list->tail = tmp_node;
		list->len++;
		return LL_OK;
	} else {
		tmp_node->next = list->head;
		list->head->prev = tmp_node;
		list->head = tmp_node;
		list->len++;
		return LL_OK;
	}
}

int ll_add_last(LinkedList *list, double value) {
	Node *tmp_node = malloc(sizeof *tmp_node);

	if (!tmp_node) return LL_ERR_NOMEM;

	tmp_node->value = value;
	tmp_node->prev = NULL;
	tmp_node->next = NULL;

	if (ll_is_empty(list)) {
		list->head = tmp_node;
		list->tail = tmp_node;
	} else {
		list->tail->next = tmp_node;
		tmp_node->prev = list->tail;
		list->tail = tmp_node;
	}

	list->len++;
	return LL_OK;
}

int ll_insert(LinkedList *list, size_t i, double value) {

	if (i > list->len) return LL_ERR_INDEX;

	if (i == 0) return ll_add_first(list, value);

	if (i == list->len) return ll_add_last(list, value);

	Node *tmp_node = malloc(sizeof *tmp_node);

	if (!tmp_node) return LL_ERR_NOMEM;
	tmp_node->value = value;
	tmp_node->prev = NULL;
	tmp_node->next = NULL;

	Node *curr = list->head;

	for (size_t idx = 0; idx < i; idx++) {
		curr = curr->next;
	}

	tmp_node->prev = curr->prev;
	tmp_node->next = curr;
	curr->prev->next = tmp_node;
	curr->prev = tmp_node;
	list->len++;
	return LL_OK;
}


/* --------- Reading ---------- */

int ll_get_first(const LinkedList *list, double *out) {
	if (ll_is_empty(list)) return LL_ERR_EMPTY;

	if (out != NULL) {
		*out = list->head->value;
	}

	return LL_OK;
}

int ll_get_last(const LinkedList *list, double *out) {
	if (ll_is_empty(list)) return LL_ERR_EMPTY;

	if (out != NULL) {
		*out = list->tail->value;
	}

	return LL_OK;
}

int ll_get(const LinkedList *list, size_t i, double *out) {
	if (i >= list->len) return LL_ERR_INDEX;

	Node *curr = list->head;

	for (size_t idx = 0; idx < i; idx++) {
		curr = curr->next;
	}

	if (out != NULL) {
		*out = curr->value;
	}

	return LL_OK;
}

int ll_set(LinkedList *list, size_t i, double value) {
	if (i >= list->len) return LL_ERR_INDEX;

	Node *curr = list->head;

	for (size_t idx = 0; idx < i; idx++) {
		curr = curr->next;
	}

	curr->value = value;

	return LL_OK;
}


/* ----------- Removing ----------- */

int ll_remove_first(LinkedList *list, double *out) {
	if (ll_is_empty(list)) return LL_ERR_EMPTY;

	if (list->head == list->tail) {
		if (out != NULL) {
			*out = list->head->value;
		}

		free(list->head);
		list->head = NULL;
		list->tail = NULL;
	} else {
		if (out != NULL) {
			*out = list->head->value;
		}
		Node *curr = list->head;
		list->head = list->head->next;
		list->head->prev = NULL;
		free(curr);
	}

	list->len--;
	return LL_OK;
}

int ll_remove_last(LinkedList *list, double *out) {
	if (list->head == list->tail) return ll_remove_first(list, out);

	if (out != NULL) {
		*out = list->tail->value;
	}

	Node *curr = list->tail;
	list->tail = list->tail->prev;
	list->tail->next = NULL;
	free(curr);

	list->len--;
	return LL_OK;
}

int ll_remove_at(LinkedList *list, size_t i, double *out) {
	if (i >= list->len) return LL_ERR_INDEX;

	if (i == 0) return ll_remove_first(list, out);

	if (i == list->len - 1) return ll_remove_last(list, out);

	Node *curr = list->head;

	for (size_t idx = 0; idx < i; idx++) {
		curr = curr->next;
	}

	if (out != NULL) *out = curr->value;

	curr->prev->next = curr->next;
	curr->next->prev = curr->prev;
	free(curr);
	list->len--;

	return LL_OK;
}

/* -------- Search -------- */

long ll_index_of(const LinkedList *list, double value) {
	if (ll_is_empty(list)) return -1L;

	Node *curr = list->head;

	size_t idx = 0;

	for( ; idx < list->len; idx++) {
		if (curr->value == value) {
			return idx;
		}
		curr = curr->next;
	}

	return -1L;
}

int ll_contains(const LinkedList *list, double value) {
	if (ll_is_empty(list)) return 0;

	Node *curr = list->head;

	while (curr != NULL && curr->value != value) curr = curr->next;

	return curr != NULL;
}

/* ----------- Bonus ------------- */

void ll_reverse(LinkedList *list) {
	if (ll_is_empty(list)) return;

	Node *curr = list->tail;

	while (curr != NULL) {
		Node *curr_prev = curr->prev;
		Node *curr_next = curr->next;

		curr->prev = curr_next;
		curr->next = curr_prev;

		curr = curr->next;
	}

	Node *old_head = list->head;
	list->head = list->tail
	list->tail = old_head;
}