#include "buffer.h"
#include <stdlib.h>

char *buffer_next(struct buffer *self)
{
    if (self->head.buffer == NULL) {
        self->head.buffer = malloc(BUFFER_SIZE);
        self->tail = &self->head;
    } else {
        self->tail->next = calloc(1, sizeof(struct buffer_node));
        self->tail = self->tail->next;
        self->tail->buffer = malloc(BUFFER_SIZE);
    }

    return self->tail->buffer;
}

void buffer_print(struct buffer *self, FILE *stream)
{
    struct buffer_node *iter = &self->head;

    while (iter != NULL) {
        fprintf(stream, "%s", iter->buffer);
        iter = iter->next;
    }
}
