# Portfolio Assignment 02 – Queue (queue variant)

## Brief description of the solution

The queue is implemented as a singly linked list with the given types
`QueueElement` and `Queue` (unchanged). `first_element` points to the front
(next element to be removed), `last_element` points to the back (last element
inserted). An empty queue has two `NULL` pointers. Only the elements are
allocated dynamically (`malloc`), the `Queue` variable is created by the caller.

| Function | Behaviour | Complexity |
|---|---|---|
| `queue_init` | sets both pointers to `NULL` | O(1) |
| `queue_enqueue` | allocates an element and appends it via `last_element` (no iteration); returns `0` on success, `-1` if `malloc` fails (queue unchanged) | O(1) |
| `queue_dequeue` | removes the front element, stores its value in `*value`, frees the element; returns `0` on success, `-1` if the queue is empty (`*value` not modified) | O(1) |
| `queue_size` | counts the elements by iterating over the list | O(n) |
| `queue_contains` | returns `1` if the value exists, otherwise `0`; does not modify the queue | O(n) |
| `queue_clear` | frees all elements (the `next` pointer is saved before `free`), then sets both pointers to `NULL`; works for an empty queue and can be called repeatedly | O(n) |
| `queue_reverse` (bonus) | reverses the order by re-linking the existing elements; no allocation, no copying | O(n) |

`queue_print` is the given function and is unchanged.

## Compile and run

With the provided `main.c` (without bonus test):

```
gcc -std=c11 -Wall -Wextra -g -fsanitize=address -o queue_test main.c queue.c
./queue_test
```

With the bonus test (`queue_reverse`):

```
gcc -std=c11 -Wall -Wextra -g -fsanitize=address -DTEST_BONUS -o queue_test main.c queue.c
./queue_test
```

The code compiles without warnings and runs without AddressSanitizer errors
or memory leaks.

## Example output

```
Test: empty queue
  expected: []
  actual:   []
Test: enqueue and dequeue
  expected: [10, 20, 30]
  actual:   [10, 20, 30]
Test: queue with exactly one element
Test: contains
Test: clear
Test: many elements, first in first out
Test: reverse (bonus)
  expected: [3, 2, 1]
  actual:   [3, 2, 1]

74 checks, 0 failed
All tests passed.
```

## Empty queue and queue with exactly one element

**`queue_enqueue`**

- *Empty queue* (`last_element == NULL`): the new element becomes both
  `first_element` and `last_element`. `first_element` must be set here,
  because there is no `last_element->next` that could be used.
- *Queue with one element*: `first_element == last_element`. The new element is
  linked behind it with `last_element->next = new_element`, and then
  `last_element` is moved to the new element. `first_element` stays unchanged.
- If `malloc` fails, the function returns `-1` before the queue is touched.

**`queue_dequeue`**

- *Empty queue*: returns `-1` immediately, `*value` is not modified.
- *Queue with one element*: the element is removed, so `first_element` becomes
  `NULL` (it takes over `removed->next`, which is `NULL`). Because
  `last_element` would still point to the freed element (dangling pointer), it
  is explicitly set to `NULL` as well. Afterwards the queue is a valid empty
  queue and can be used again.
- *Several elements*: only `first_element` is moved to the next element;
  `last_element` stays unchanged.

## Bonus task

**The bonus task is implemented.** `queue_reverse` was declared in `queue.h`
directly before `#endif`; no other change was made to `queue.h`. The function
walks once over the list and reverses every `next` pointer (using the three
pointers `previous`, `current` and `next`). Afterwards the old front element is
the new `last_element` and the last visited element is the new `first_element`.
It works for an empty queue, a queue with one element and several elements.
