CC=gcc
CPPFLAGS=-D_DEFAULT_SOURCE
CFLAGS=-std=c99 -pedantic -Werror -Wall -Wextra -Wvla -fvisibility=hidden -fPIC
LDFLAGS=-shared -Wl,--no-undefined

SRCS=src/malloc.c src/utils.c
OBJS=$(SRCS:.c=.o)

.PHONY: all library check clean
all: library

library: $(OBJS)
	$(CC) $(LDFLAGS) -o libmalloc.so $^

clean:
	$(RM) $(OBJS) libmalloc.so src/*.o
