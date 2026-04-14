#ifndef UTILS_H
#define UTILS_H

#include "malloc.h"

struct free_list *to_fl(void *ptr);
size_t align(size_t size);
struct free_list *getmem(size_t size);
void fl_add(struct free_list *blk);
void fl_remove(struct free_list *blk);
void split_blk(struct free_list *blk, size_t size);
struct free_list *find_blk(size_t size);

#endif // UTILS_H
