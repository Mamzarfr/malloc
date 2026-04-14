#ifndef MALLOC_H
#define MALLOC_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define ASIZE sizeof(long double)
#define FLSIZE sizeof(struct free_list)
#define MIN_SIZE 48

struct free_list
{
    size_t size;
    size_t used;
    struct free_list *next;
    struct free_list *prev;
};

#endif // MALLOC_H
