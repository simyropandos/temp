#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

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

void queue_init(Queue *q)
{
    q->first_element = NULL;
    q->last_element = NULL;
}

int queue_enqueue(Queue *q, int value)
{
    QueueElement *element = malloc(sizeof(QueueElement));
    if (element == NULL)
    {
        return -1;
    }
    element->value = value;
    element->next = NULL;

    if (q->last_element == NULL)
    {
        q->first_element = element;
    }
    else
    {
        q->last_element->next = element;
    }
    q->last_element = element;
    return 0;
}

int queue_dequeue(Queue *q, int *value)
{
    if (q->first_element == NULL)
    {
        return -1; 
    }
    QueueElement *removed = q->first_element;
    *value = removed->value;
    q->first_element = removed->next;
    if (q->first_element == NULL)
    {
        q->last_element = NULL;
    }
    free(removed);
    return 0;
}

size_t queue_size(const Queue *q)
{
    size_t count = 0;
    for (const QueueElement *e = q->first_element; e != NULL; e = e->next)
    {
        count++;
    }
    return count;
}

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
    q->last_element = q->first_element;
    q->first_element = previous;        
}
