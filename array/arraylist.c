#include "arraylist.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/* -------- Lifecycle -------- */

void al_init(ArrayList *list) {
	list->data = NULL;
	list->len = 0;
	list->cap = 0;
}

int al_init_cap(ArrayList *list, size_t cap) {
	al_init(list);
	if (cap == 0) {
		return AL_OK;
	}

	if (cap > SIZE_MAX / sizeof *list->data) {
		return AL_ERR_NOMEM;
	}

	double *tmp_arr = malloc(cap * sizeof *tmp_arr);

	// check the memory allocation
	if (!tmp_arr) return AL_ERR_NOMEM;

	list->data = tmp_arr;
	list->len = 0;
	list->cap = cap;

	return AL_OK;
}

void al_free(ArrayList *list) {
	free(list->data);
	list->data = NULL;
	list->len = 0;
	list->cap = 0;
}

/* --------- Size ----------- */

size_t al_size(const ArrayList *list) {
	return list->len;
}

int al_is_empty(const ArrayList *list) {
	return list->len == 0;
}

int al_is_full(const ArrayList *list) {
	return list->len == list->cap;
}

/* -------- Access ---------- */

int al_get(const ArrayList *list, size_t i, double *out) {
	if (i >= list->len) return AL_ERR_INDEX;

	if (out != NULL) {
		*out = list->data[i];
	}

	return AL_OK;
}

int al_set(ArrayList *list, size_t i, double value) {
	if (i >= list->len) return AL_ERR_INDEX;

	list->data[i] = value;

	return AL_OK;
}

/* ----------- Modification ---------- */

int al_add(ArrayList *list, double value) {
	if (list->len == list->cap) {
		int signal = al_reserve(list, list->len + 1);
		if (signal != AL_OK) return signal;
	}
	list->data[list->len] = value;
	list->len = list->len + 1;
	return AL_OK;
}

int al_insert(ArrayList *list, size_t i, double value) {
	if (i > list->len) return AL_ERR_INDEX;

	int reserve_signal = al_reserve(list, list->len + 1);

	if (reserve_signal != AL_OK) return reserve_signal;

	double *tmp_arr = malloc(list->cap * sizeof *tmp_arr);

	if (!tmp_arr) return AL_ERR_NOMEM;

	tmp_arr[i] = value;
	int left_pointer = i - 1;
	int right_pointer = i;

	while (left_pointer >= 0) {
		tmp_arr[left_pointer] = list->data[left_pointer];
		left_pointer--;
	}

	while (right_pointer < list->len) {
		tmp_arr[right_pointer + 1] = list->data[right_pointer];
		right_pointer++;
	}

	free(list->data);
	list->data = tmp_arr;
	list->len++;

	return AL_OK;
}

int al_remove_at(ArrayList *list, size_t i, double *out) {
	if (i >= list->len) return AL_ERR_INDEX;

	double *tmp_arr = malloc(list->cap * sizeof *tmp_arr);

	if (!tmp_arr) return AL_ERR_NOMEM;

	if (out != NULL) *out = list->data[i];

	int left_pointer = i - 1;
	int right_pointer = i + 1;

	while (left_pointer >= 0) {
		tmp_arr[left_pointer] = list->data[left_pointer];
		left_pointer--;
	}

	while (right_pointer < list->len) {
		tmp_arr[right_pointer - 1] = list->data[right_pointer];
		right_pointer++;
	}

	free(list->data);
	list->data = tmp_arr;
	list->len--;

	return AL_OK;
}

int al_pop(ArrayList *list, double *out) {
	if (al_is_empty(list)) return AL_ERR_EMPTY;

	if (out != NULL) *out = list->data[list->len - 1];
	list->len--;

	return AL_OK;
}

void al_clear(ArrayList *list) {
	list->len = 0;
}

/* ----------- Search ------------ */
long al_index_of(const ArrayList *list, double value) {
	if (al_is_empty(list)) return -1;

	long tmp_idx = 0L; 

	while (tmp_idx < list->len) {
		if (list->data[tmp_idx] == value) break;

		tmp_idx++;
	}

	return tmp_idx == list->len ? -1L : tmp_idx;
}

int al_contains(const ArrayList *list, double value) {
	if (al_is_empty(list)) return 0;

	size_t tmp_idx = 0;

	while (tmp_idx < list->len) {
		if (list->data[tmp_idx] == value) break;

		tmp_idx++;
	}

	return tmp_idx == list->len ? 0 : 1;
}

/* ----------- Capacity -------------- */

int al_reserve(ArrayList *list, size_t min_cap) {
	// 1. Already big enough? Nothing to do.
	if (list->cap >= min_cap) return AL_OK;

	// 2. Choose new_cap:
    //    start from cap (or a default like 8 if cap is 0),
    //    double until new_cap >= min_cap
	size_t new_cap = list->cap == 0 ? 8 : list->cap;
	while (new_cap < min_cap) {
		if (new_cap > SIZE_MAX / 2) {   // doubling would overflow
	        new_cap = min_cap;
	        break;
    	}
		new_cap *= 2;
	}

	// 3. Overflow check: is new_cap * sizeof *list->data too big for size_t?
    //    (compare new_cap against SIZE_MAX / sizeof *list->data)
    if (new_cap > SIZE_MAX / sizeof *list->data) return AL_ERR_NOMEM;

    // 4. realloc(list->data, ...) into a temporary pointer.
    //    If it returns NULL: return AL_ERR_NOMEM; the list is unchanged.
    double *tmp = realloc(list->data, new_cap * sizeof *tmp);

    if (tmp == NULL) {
    	return AL_ERR_NOMEM;
    }
    list->data = tmp;
    list->cap = new_cap;

    return AL_OK;
}

int al_shrink_to_fit(ArrayList *list) {
	// 1. If the length of the list (the number of the elements) == the capacity,
	//    Do nothing.
	if (list->len == list->cap) {
		return AL_OK;
	}

	// 2. If nothing stored in the list, free the list and reset everything to 0.
	if (list->len == 0) {
		al_free(list);
		return AL_OK;
	}

	// 3. If length < cap, trim the cap to length
	double *tmp = realloc(list->data, list->len * sizeof *tmp);

	if (tmp == NULL) return AL_ERR_NOMEM;

	list->data = tmp;
	list->cap = list->len;

	return AL_OK;

}

