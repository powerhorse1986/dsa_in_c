#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <stddef.h> /* size_t */

enum {
	AL_OK = 0,
	AL_ERR_NOMEM = -1, /* allocation failed */
	AL_ERR_INDEX = -2, /* index out of range */
	AL_ERR_EMPTY = -3, /* operation on empty list */
};

typedef struct {
	double *data; /* heap buffer; NULL when nothing is allocated */
	size_t len; /* number of elements in use */
	size_t cap; /* number of slots allocated */
} ArrayList;


/* ------------- Lifecycle -------------- */
/* new ArrayList()
 * Make an empty list. Allocates nothing. Cannot fail*/
void al_init(ArrayList *list);

/* new ArrayList(capacity)
 * Make an empty list with room for at least 'cap' elements.
 * Returns AL_OK or AL_ERR_NOMEN */
int al_init_cap(ArrayList *list, size_t cap);

/* Free the buffer and leave the list empty and reusable (as after al_init).
 * Safe to call twice */
void al_free(ArrayList *list);

/* -------------- Size --------------- */

/* size(): number of elements. */
size_t size(const ArrayList *list);

/* isEmpty(): 1 if empty, 0 otherwise. */
int al_is_empty(const ArrayList *list);

/* ------------ Access -------------- */

/* get(i): store element i into *out
 * Return AL_OK, or AL_ERR_INDEX if i >= size. */
int al_get(const ArrayList *list, size_t i, double *out);

/* set(i, v): replace element i.
 * Return AL_OK or AL_ERR_INDEX. */
int al_set(ArrayList *list, size_t i, double value);

/* ------------ Modification -------------- */

/* add(v): append to the end, growing if needed.
 * Return AL_OK or AL_ERR_NOMEN. */
int al_add(ArrayList *list, double value);

/* add(i, v): insert at index i, shifting later elements right;
 * i == size is allowed (same as append).
 * Return AL_OK, AL_ERR_INDEX (i > size), or AL_ERR_NOMEN. */
int al_insert(ArrayList *list, size_t i, double value);

/* remove(i): remove element i, shifting later elements left.
 * If out is not NULL, store the removed value in *out.
 * Return AL_OK or AL_ERR_INDEX. */
int al_remove_at(ArrayList *list, size_t i, double *out);

/* Remove the last element. If out is not NULL, store it in *out.
 * Return AL_OK or AL_ERR_INDEX. */
int al_pop(ArrayList *list, double *out);

/* clear(): remove all elements but keep the allocated buffer. */
void al_clear(ArrayList *list);

/* ------------------ Search ------------------- */

/* indexOf(v): index of the first element == value, or -1 if absent. */
long al_index_of(const ArrayList *list, double value);

/* contains(v): 1 if present, 0 otherwise. */
int al_contains(const ArrayList *list, double value);

/* ------------------ Capacity ----------------- */

/* ensureCapacity(n): make sure cap >= min_cap. Never shrinks.
 * Return AL_OK or AL_ERR_NOMEM */
int al_reserve(ArrayList *list, size_t min_cap);

/* trimToSize(): reduce cap to exactly size (free the buffer if size is 0).
 * Return AL_OK or AL_ERR_NOMEM. */
int al_shrink_to_fit(ArrayList *list);

#endif