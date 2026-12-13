#ifndef BUFFER_H
#define BUFFER_H

#include <tamtypes.h>

// Growable array of fixed-size elements, adapted from amiga-browser.
// The block may move when it grows, so keep indexes, not pointers,
// across any call that can add elements.
typedef struct
{
    void *data;     // element storage (NULL until first growth)
    u32 capacity;   // allocated size, in elements
    u32 count;      // elements in use
    u32 size;       // size of one element, in bytes
} buffer_t;

#define BUFFER_INIT(type) {NULL, 0, 0, sizeof(type)}

void buffer_init(buffer_t *buffer, u32 size);
void buffer_cleanup(buffer_t *buffer);                   // frees the storage
void buffer_clear(buffer_t *buffer);                     // drops contents, keeps storage
int buffer_reserve(buffer_t *buffer, u32 capacity);      // 0 on success
int buffer_resize(buffer_t *buffer, u32 count);          // 0 on success, new elements are not cleared
void *buffer_emplace_back(buffer_t *buffer);             // zeroed new element, or NULL
void *buffer_at(const buffer_t *buffer, u32 i);          // NULL if out of range

#endif
