#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

/*
 * Implementation of the queue functions declared in queue.h.
 * The function queue_print below is given and must not be changed.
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

/* Initializes q as an empty queue: both pointers are NULL. */
void queue_init(Queue *q)
{
    q->first_element = NULL;
    q->last_element = NULL;
}

/* Appends value at the back. The back is reached via last_element,
 * so no iteration is necessary. */
int queue_enqueue(Queue *q, int value)
{
    QueueElement *element = malloc(sizeof(QueueElement));
    if (element == NULL)
    {
        return -1; /* queue stays unchanged */
    }
    element->value = value;
    element->next = NULL;

    if (q->last_element == NULL)
    {
        /* empty queue: the new element is the first and the last one */
        q->first_element = element;
    }
    else
    {
        q->last_element->next = element;
    }
    q->last_element = element;
    return 0;
}

/* Removes the first element and stores its value in *value. */
int queue_dequeue(Queue *q, int *value)
{
    if (q->first_element == NULL)
    {
        return -1; /* empty queue: *value is not modified */
    }
    QueueElement *removed = q->first_element;
    *value = removed->value;
    q->first_element = removed->next;
    if (q->first_element == NULL)
    {
        /* the last element was removed: the queue is empty again */
        q->last_element = NULL;
    }
    free(removed);
    return 0;
}

/* Counts the elements by iterating over the list. */
size_t queue_size(const Queue *q)
{
    size_t count = 0;
    for (const QueueElement *e = q->first_element; e != NULL; e = e->next)
    {
        count++;
    }
    return count;
}

/* Returns 1 if value is stored in at least one element, otherwise 0. */
int queue_contains(const Queue *q, int value)
{
    for (const QueueElement *e = q->first_element; e != NULL; e = e->next)
    {
        if (e->value == value)
        {
            return 1;
        }
    }
    return 0;
}

/* Frees all elements. The next pointer is saved before free is called. */
void queue_clear(Queue *q)
{
    QueueElement *current = q->first_element;
    while (current != NULL)
    {
        QueueElement *next = current->next;
        free(current);
        current = next;
    }
    q->first_element = NULL;
    q->last_element = NULL;
}

/* Bonus: reverses the queue by re-linking the existing elements. */
void queue_reverse(Queue *q)
{
    QueueElement *previous = NULL;
    QueueElement *current = q->first_element;
    while (current != NULL)
    {
        QueueElement *next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }
    q->last_element = q->first_element; /* old front is the new back */
    q->first_element = previous;        /* old back is the new front */
}
