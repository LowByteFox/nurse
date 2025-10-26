#ifndef BUFFER_H
#define BUFFER_H

#include <stdio.h>
#define BUFFER_SIZE 256

struct buffer_node {
    char *buffer;
    struct buffer_node *next;
};

struct buffer {
    struct buffer_node head;
    struct buffer_node *tail;
};

char *buffer_next(struct buffer *self);
void buffer_print(struct buffer *self, FILE *stream);

#endif
