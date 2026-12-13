//--------------------------------------------------------------
// File name:    buffer.c
//--------------------------------------------------------------
// Growable array, adapted from amiga-browser.
// Grows by 1.5x with a minimum step of BUFFER_MIN_GROW elements, so filling
// a listing costs only a few reallocations and keeps EE heap fragmentation low.
//--------------------------------------------------------------
#include <stdlib.h>
#include <string.h>
#include "buffer.h"

#define BUFFER_MIN_GROW 64  // elements

void buffer_init(buffer_t *buffer, u32 size)
{
    buffer->data = NULL;
    buffer->capacity = 0;
    buffer->count = 0;
    buffer->size = size;
}

void buffer_cleanup(buffer_t *buffer)
{
    free(buffer->data);
    buffer->data = NULL;
    buffer->capacity = 0;
    buffer->count = 0;
}

void buffer_clear(buffer_t *buffer)
{
    buffer->count = 0;
}

int buffer_reserve(buffer_t *buffer, u32 capacity)
{
    u32 grow;
    void *data;

    if (capacity <= buffer->capacity && buffer->data != NULL)
        return 0;

    grow = buffer->capacity + (buffer->capacity >> 1);
    if (grow < buffer->capacity + BUFFER_MIN_GROW)
        grow = buffer->capacity + BUFFER_MIN_GROW;
    if (capacity < grow)
        capacity = grow;

    data = realloc(buffer->data, capacity * buffer->size);
    if (data == NULL)
        return -1;  // old block is still valid
    buffer->data = data;
    buffer->capacity = capacity;
    return 0;
}

int buffer_resize(buffer_t *buffer, u32 count)
{
    if (buffer_reserve(buffer, count) < 0)
        return -1;
    buffer->count = count;
    return 0;
}

void *buffer_emplace_back(buffer_t *buffer)
{
    char *item;

    if (buffer_reserve(buffer, buffer->count + 1) < 0)
        return NULL;
    item = (char *)buffer->data + buffer->count * buffer->size;
    memset(item, 0, buffer->size);
    buffer->count++;
    return item;
}

void *buffer_at(const buffer_t *buffer, u32 i)
{
    if (i >= buffer->count)
        return NULL;
    return (char *)buffer->data + i * buffer->size;
}
//--------------------------------------------------------------
// End of file:  buffer.c
//--------------------------------------------------------------
