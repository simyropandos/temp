#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef struct QueueElement
{
    int value;
    struct QueueElement *next;
} QueueElement;

typedef struct Queue
{
    QueueElement *first_element;
    QueueElement *last_element;
} Queue;

/* Initializes q as an empty queue. */
void queue_init(Queue *q);

/* Appends value at the back of the queue.
 * Returns 0 on success and -1 if no memory could be allocated. */
int queue_enqueue(Queue *q, int value);

/* Removes the first element and stores its value in *value.
 * Returns 0 on success and -1 if the queue is empty. */
int queue_dequeue(Queue *q, int *value);

/* Returns the number of elements in the queue. */
size_t queue_size(const Queue *q);

/* Returns 1 if value is contained in the queue and 0 otherwise. */
int queue_contains(const Queue *q, int value);

/* Removes all elements and frees their memory. The queue is empty afterwards. */
void queue_clear(Queue *q);

/* Given: prints the queue from front to back, e.g. [10, 20, 30]. */
void queue_print(const Queue *q);

void queue_reverse(Queue *q);
#endif
