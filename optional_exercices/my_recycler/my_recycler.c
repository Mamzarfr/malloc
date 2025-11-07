#include "my_recycler.h"

#include <stdlib.h>

struct recycler *recycler_create(size_t block_size, size_t total_size)
{
    if ((block_size % sizeof(long double) != 0) || block_size == 0
        || total_size == 0 || (total_size % block_size != 0))
        return NULL;

    struct recycler *r = malloc(sizeof(struct recycler));
    if (!r)
        return NULL;

    r->chunk = calloc(1, total_size);
    if (!r->chunk)
    {
        free(r);
        return NULL;
    }

    r->block_size = block_size;
    r->capacity = total_size / block_size;
    r->free = r->chunk;

    char *start = r->chunk;
    for (size_t i = 0; i < r->capacity; i++)
    {
        void *cur = start + (i * block_size);
        struct free_list *tmp = cur;
        if (i == r->capacity - 1)
        {
            tmp->next = NULL;
            break;
        }
        void *next = start + ((i + 1) * block_size);
        tmp->next = next;
        continue;
    }

    return r;
}

void recycler_destroy(struct recycler *r)
{
    if (!r)
        return;

    free(r->chunk);
    free(r);
}

void *recycler_allocate(struct recycler *r)
{
    if (!r || !r->free)
        return NULL;

    void *res = r->free;
    struct free_list *fl = r->free;
    r->free = fl->next;

    return res;
}

void recycler_free(struct recycler *r, void *block)
{
    if (!r || !block)
        return;

    struct free_list *fl = block;
    fl->next = r->free;
    r->free = block;
}
