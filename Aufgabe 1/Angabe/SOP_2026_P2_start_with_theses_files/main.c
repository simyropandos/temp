/*
 * Test program for the queue (Portfolio Assignment 02).
 *
 * Compile: gcc -std=c11 -Wall -Wextra -g -fsanitize=address -o queue_test main.c queue.c
 * Run:     ./queue_test
 *
 * If you have implemented the bonus function queue_reverse, add the option
 * -DTEST_BONUS to the compile command. Then queue_reverse is tested as well.
 *
 * The program prints a line for every failed check and a summary at the end.
 */

#include <stdio.h>

#include "queue.h"

static int checks = 0;
static int failures = 0;

#define CHECK(condition)                                                  \
    do                                                                    \
    {                                                                     \
        checks++;                                                         \
        if (!(condition))                                                 \
        {                                                                 \
            failures++;                                                   \
            printf("  FAILED (line %d): %s\n", __LINE__, #condition);     \
        }                                                                 \
    } while (0)

static void test_empty_queue(void)
{
    printf("Test: empty queue\n");
    Queue q;
    int value = 99;

    queue_init(&q);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);
    CHECK(queue_size(&q) == 0);
    CHECK(queue_contains(&q, 1) == 0);
    CHECK(queue_dequeue(&q, &value) == -1);
    CHECK(value == 99);

    printf("  expected: []\n  actual:   ");
    queue_print(&q);

    queue_clear(&q);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);
}

static void test_enqueue_and_dequeue(void)
{
    printf("Test: enqueue and dequeue\n");
    Queue q;
    int value = 0;

    queue_init(&q);
    CHECK(queue_enqueue(&q, 10) == 0);
    CHECK(queue_enqueue(&q, 20) == 0);
    CHECK(queue_enqueue(&q, 30) == 0);
    CHECK(queue_size(&q) == 3);
    CHECK(q.first_element != NULL && q.first_element->value == 10);
    CHECK(q.last_element != NULL && q.last_element->value == 30);

    printf("  expected: [10, 20, 30]\n  actual:   ");
    queue_print(&q);

    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 10);
    CHECK(queue_size(&q) == 2);
    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 20);
    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 30);

    /* after the last element was removed, the queue is empty again */
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);
    CHECK(queue_size(&q) == 0);
    CHECK(queue_dequeue(&q, &value) == -1);
    CHECK(value == 30);

    queue_clear(&q);
}

static void test_one_element(void)
{
    printf("Test: queue with exactly one element\n");
    Queue q;
    int value = 0;

    queue_init(&q);
    CHECK(queue_enqueue(&q, 7) == 0);
    CHECK(q.first_element != NULL);
    CHECK(q.first_element == q.last_element);
    CHECK(queue_size(&q) == 1);
    CHECK(queue_contains(&q, 7) == 1);

    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 7);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);

    /* the queue can be used again */
    CHECK(queue_enqueue(&q, 8) == 0);
    CHECK(queue_enqueue(&q, 9) == 0);
    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 8);
    CHECK(queue_size(&q) == 1);

    queue_clear(&q);
}

static void test_contains(void)
{
    printf("Test: contains\n");
    Queue q;

    queue_init(&q);
    queue_enqueue(&q, 5);
    queue_enqueue(&q, 5);
    queue_enqueue(&q, -3);
    queue_enqueue(&q, 0);

    CHECK(queue_contains(&q, 5) == 1);
    CHECK(queue_contains(&q, -3) == 1);
    CHECK(queue_contains(&q, 0) == 1);
    CHECK(queue_contains(&q, 4) == 0);
    /* contains must not modify the queue */
    CHECK(queue_size(&q) == 4);
    CHECK(q.first_element != NULL && q.first_element->value == 5);
    CHECK(q.last_element != NULL && q.last_element->value == 0);

    queue_clear(&q);
}

static void test_clear(void)
{
    printf("Test: clear\n");
    Queue q;
    int value = 0;

    queue_init(&q);
    for (int i = 0; i < 5; i++)
    {
        queue_enqueue(&q, i);
    }
    queue_clear(&q);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);
    CHECK(queue_size(&q) == 0);

    /* clear works for an empty queue and can be called several times */
    queue_clear(&q);
    queue_clear(&q);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);

    /* the queue can be used after clear */
    CHECK(queue_enqueue(&q, 42) == 0);
    CHECK(queue_dequeue(&q, &value) == 0);
    CHECK(value == 42);

    queue_clear(&q);
}

static void test_many_elements(void)
{
    printf("Test: many elements, first in first out\n");
    Queue q;
    int value = 0;
    int in_order = 1;

    queue_init(&q);
    for (int i = 0; i < 1000; i++)
    {
        queue_enqueue(&q, i);
    }
    CHECK(queue_size(&q) == 1000);

    for (int i = 0; i < 1000; i++)
    {
        if (queue_dequeue(&q, &value) != 0 || value != i)
        {
            in_order = 0;
        }
    }
    CHECK(in_order == 1);
    CHECK(queue_size(&q) == 0);

    /* alternating enqueue and dequeue */
    for (int i = 0; i < 1000; i++)
    {
        queue_enqueue(&q, i);
        queue_enqueue(&q, i);
        queue_dequeue(&q, &value);
    }
    CHECK(queue_size(&q) == 1000);

    /* the queue is not emptied on purpose: queue_clear must free the rest */
    queue_clear(&q);
    CHECK(queue_size(&q) == 0);
}

#ifdef TEST_BONUS
static void test_reverse(void)
{
    printf("Test: reverse (bonus)\n");
    Queue q;
    int value = 0;

    queue_init(&q);
    queue_reverse(&q);
    CHECK(q.first_element == NULL);
    CHECK(q.last_element == NULL);

    queue_enqueue(&q, 1);
    queue_reverse(&q);
    CHECK(q.first_element != NULL);
    CHECK(q.first_element == q.last_element);
    CHECK(q.first_element->value == 1);

    queue_enqueue(&q, 2);
    queue_enqueue(&q, 3);
    queue_reverse(&q);
    printf("  expected: [3, 2, 1]\n  actual:   ");
    queue_print(&q);
    CHECK(q.first_element != NULL && q.first_element->value == 3);
    CHECK(q.last_element != NULL && q.last_element->value == 1);
    CHECK(q.last_element != NULL && q.last_element->next == NULL);

    /* last_element must be correct, so that enqueue still works */
    queue_enqueue(&q, 0);
    CHECK(queue_size(&q) == 4);
    CHECK(queue_dequeue(&q, &value) == 0 && value == 3);
    CHECK(queue_dequeue(&q, &value) == 0 && value == 2);
    CHECK(queue_dequeue(&q, &value) == 0 && value == 1);
    CHECK(queue_dequeue(&q, &value) == 0 && value == 0);
    CHECK(queue_size(&q) == 0);

    queue_clear(&q);
}
#endif

int main(void)
{
    test_empty_queue();
    test_enqueue_and_dequeue();
    test_one_element();
    test_contains();
    test_clear();
    test_many_elements();
#ifdef TEST_BONUS
    test_reverse();
#endif

    printf("\n%d checks, %d failed\n", checks, failures);
    if (failures == 0)
    {
        printf("All tests passed.\n");
        return 0;
    }
    return 1;
}
