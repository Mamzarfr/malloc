#include "allocator.h"

#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

struct blk_allocator *blka_new(void)
{
    struct blk_allocator *blka = malloc(sizeof(struct blk_allocator));
    if (!blka)
        return NULL;

    blka->meta = NULL;
    return blka;
}

struct blk_meta *blka_alloc(struct blk_allocator *blka, size_t size)
{
    long tmp = sysconf(_SC_PAGESIZE);
    if (tmp == -1)
        return NULL;

    size_t psize = tmp;
    size_t total = sizeof(struct blk_meta) + size;
    size_t pages = 1;

    if (total > psize)
        pages = (total + psize - 1) / psize;

    void *block = mmap(NULL, pages * psize, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (block == MAP_FAILED)
        return NULL;

    struct blk_meta *blkm = block;
    blkm->next = blka->meta;
    blkm->size = pages * psize - sizeof(struct blk_meta);
    blka->meta = blkm;

    return blkm;
}

void blka_free(struct blk_meta *blk)
{
    munmap(blk, sizeof(struct blk_meta) + blk->size);
}

void blka_pop(struct blk_allocator *blka)
{
    if (!blka->meta)
        return;

    struct blk_meta *tmp = blka->meta;
    blka->meta = blka->meta->next;
    blka_free(tmp);
}

void blka_delete(struct blk_allocator *blka)
{
    while (blka->meta)
        blka_pop(blka);

    free(blka);
}
