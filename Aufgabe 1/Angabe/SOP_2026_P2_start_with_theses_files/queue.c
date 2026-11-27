#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

/*
 * TODO: Implement the following functions that are declared in queue.h:
 *
 *   queue_init, queue_enqueue, queue_dequeue,
 *   queue_size, queue_contains, queue_clear
 *
 * Do not change the function queue_print below.
 */

/* Given in the assignment: do not change this function. */
void queue_print(const Queue *q)
{
    printf("[");
    for (const QueueElement *e = q->first_element; e != NULL; e = e->next)
    {
        printf("%d", e->value);
        if (e->next != NULL)
        {
            printf(", ");
        }
    }
    printf("]\n");
}
