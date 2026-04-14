#include "utils.h"

static struct free_list *fl = NULL;

struct free_list *to_fl(void *ptr)
{
    return (struct free_list *)ptr;
}

size_t align(size_t size)
{
    size_t rest = size % sizeof(long double);

    if (rest == 0)
        return size;

    size_t res;

    if (__builtin_add_overflow(size, sizeof(long double) - rest, &res))
        return 0;

    return res;
}

struct free_list *getmem(size_t size)
{
    long tmp = sysconf(_SC_PAGESIZE);
    if (tmp == -1)
        return NULL;

    size_t psize = tmp;
    size_t pages = (size + psize - 1) / psize;

    void *ptr = mmap(NULL, pages * psize, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (ptr == MAP_FAILED)
        return NULL;

    struct free_list *blk = ptr;
    blk->size = pages * psize;
    blk->used = 0;
    blk->next = NULL;
    blk->prev = NULL;

    return blk;
}

void fl_add(struct free_list *blk)
{
    blk->next = fl;
    blk->prev = NULL;

    if (fl)
        fl->prev = blk;

    fl = blk;
}

void fl_remove(struct free_list *blk)
{
    if (blk->prev)
        blk->prev->next = blk->next;
    else
        fl = blk->next;

    if (blk->next)
        blk->next->prev = blk->prev;
}

void split_blk(struct free_list *blk, size_t size)
{
    size_t _size = blk->size;

    if (_size - size >= MIN_SIZE)
    {
        blk->size = size;

        struct free_list *res = to_fl((char *)blk + size);
        res->size = _size - size;
        res->used = 0;
        res->next = NULL;
        res->prev = NULL;

        fl_add(res);
    }
}

struct free_list *find_blk(size_t size)
{
    struct free_list *cur = fl;

    while (cur)
    {
        if (cur->size >= size)
            return cur;

        cur = cur->next;
    }

    return NULL;
}
