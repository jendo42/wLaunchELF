//--------------------------------------------------------------
// File name:    sort.c
//--------------------------------------------------------------
// Non-recursive pointer quicksort, adapted from amiga-browser.
//
// Notes for the EE:
// - Only 4-byte pointers are swapped, so cache traffic stays low even
//   when the sorted objects are large (FILEINFO is ~390 bytes).
// - The explicit stack always defers the LARGER partition and loops on
//   the smaller one, so its depth never exceeds log2(count). 32 entries
//   cover any int-sized count, and nothing ever recurses on the
//   (small) main thread stack.
//--------------------------------------------------------------
#include <stddef.h>
#include "sort.h"

#define SWAP_PTR(x, y)      \
    do {                    \
        void *t_ = *(x);    \
        *(x) = *(y);        \
        *(y) = t_;          \
    } while (0)

typedef struct
{
    void **l;
    void **r;
} sort_range_t;

static void insertionSort(void **start, void **end, sort_cmp_t cmp, void *user)
{
    void **i, **j, *value;

    for (i = start + 1; i <= end; i++) {
        value = *i;
        for (j = i; j > start && cmp(*(j - 1), value, user) > 0; j--)
            *j = *(j - 1);
        *j = value;
    }
}

void sortPointers(void **base, int count, sort_cmp_t cmp, void *user)
{
    sort_range_t stack[32];
    sort_range_t *sp = stack;
    void **l, **r;

    if (base == NULL || count < 2)
        return;

    l = base;
    r = base + count - 1;

    for (;;) {
        // Small partition: finish it and take the next deferred one
        if (r - l < SORT_THRESHOLD) {
            insertionSort(l, r, cmp, user);
            if (sp == stack)
                break;
            sp--;
            l = sp->l;
            r = sp->r;
            continue;
        }

        // Median-of-three pivot; also leaves *l <= pivot <= *r as sentinels
        {
            void **mid = l + ((r - l) >> 1);
            void **i, **j, *pivot;

            if (cmp(*mid, *l, user) < 0)
                SWAP_PTR(mid, l);
            if (cmp(*r, *l, user) < 0)
                SWAP_PTR(r, l);
            if (cmp(*r, *mid, user) < 0)
                SWAP_PTR(r, mid);
            pivot = *mid;

            // Hoare partition
            i = l;
            j = r;
            while (i <= j) {
                while (cmp(*i, pivot, user) < 0)
                    i++;
                while (cmp(*j, pivot, user) > 0)
                    j--;
                if (i <= j) {
                    SWAP_PTR(i, j);
                    i++;
                    j--;
                }
            }

            // Now [l..j] <= pivot <= [i..r]. Defer the larger side,
            // continue with the smaller one to bound the stack depth.
            if ((j - l) > (r - i)) {
                if (l < j) {
                    sp->l = l;
                    sp->r = j;
                    sp++;
                }
                l = i;
            } else {
                if (i < r) {
                    sp->l = i;
                    sp->r = r;
                    sp++;
                }
                r = j;
            }
            if (l >= r) {  // nothing left on this side
                if (sp == stack)
                    break;
                sp--;
                l = sp->l;
                r = sp->r;
            }
        }
    }
}
//--------------------------------------------------------------
// End of file:  sort.c
//--------------------------------------------------------------
