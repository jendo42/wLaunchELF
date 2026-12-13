#ifndef SORT_H
#define SORT_H

// Partitions smaller than this are finished with insertion sort
#define SORT_THRESHOLD 12

// Returns <0 if 'a' goes before 'b', >0 if after, 0 if equal.
// 'user' is passed through unchanged (sort settings etc).
typedef int (*sort_cmp_t)(const void *a, const void *b, void *user);

// Sorts an array of pointers in place.
// Non-recursive quicksort (median-of-three pivot) with insertion sort for
// small partitions. Only pointers are moved, never the objects themselves,
// and stack use is fixed and small regardless of input size or order.
void sortPointers(void **base, int count, sort_cmp_t cmp, void *user);

#endif
