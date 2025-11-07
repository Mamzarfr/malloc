#include "malloc.h"

#include "utils.h"

__attribute__((visibility("default"))) void *malloc(size_t size)
{
    if (size == 0)
        return NULL;

    size_t _size;
    if (__builtin_add_overflow(size, FLSIZE, &_size))
        return NULL;

    _size = align(_size);
    if (_size == 0)
        return NULL;

    struct free_list *blk = find_blk(_size);

    if (blk)
    {
        fl_remove(blk);
        split_blk(blk, _size);
        blk->used = 1;
    }
    else
    {
        blk = getmem(_size);
        if (!blk)
            return NULL;

        if (blk->size > _size)
            split_blk(blk, _size);

        blk->used = 1;
    }

    return (char *)blk + FLSIZE;
}

__attribute__((visibility("default"))) void free(void *ptr)
{
    if (!ptr)
        return;

    struct free_list *blk = to_fl((char *)ptr - FLSIZE);

    if (!blk->used)
        return;

    blk->used = 0;

    fl_add(blk);
}

__attribute__((visibility("default"))) void *calloc(size_t nmemb, size_t size)
{
    size_t _size;
    if (__builtin_mul_overflow(nmemb, size, &_size))
        return NULL;

    void *ptr = malloc(_size);
    if (!ptr)
        return NULL;

    memset(ptr, 0, _size);

    return ptr;
}

__attribute__((visibility("default"))) void *realloc(void *ptr, size_t size)
{
    if (!ptr)
        return malloc(size);

    if (size == 0)
    {
        free(ptr);
        return NULL;
    }

    struct free_list *blk = to_fl((char *)ptr - FLSIZE);
    size_t _size = blk->size - FLSIZE;

    if (size <= _size)
        return ptr;

    void *res = malloc(size);
    if (!res)
        return NULL;

    memcpy(res, ptr, _size);
    free(ptr);

    return res;
}
