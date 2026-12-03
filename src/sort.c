#include "sort.h"

bool cocktail_sort(deque_t *deque, compare_func_t compare)
{
    if (deque == NULL || compare == NULL)
    {
        return false;
    }

    if (deque_size(deque) < 2)
    {
        return true;
    }

    node_t *left = deque_begin(deque);
    node_t *right = deque_end(deque);

    bool swapped = true;

    while (swapped && left != right)
    {
        swapped = false;
        node_t *current = left;
        while (current != right)
        {
            node_t *next = deque_next(current);

            const house_t *first = deque_get_house(current);
            const house_t *second = deque_get_house(next);

            if (compare(first, second) > 0)
            {
                if (!deque_swap(current, next))
                {
                    return false;
                }

                swapped = true;
            }

            current = next;
        }

        if (!swapped)
        {
            break;
        }

        right = deque_prev(right);

        if (left == right)
        {
            break;
        }

        swapped = false;
        current = right;

        while (current != left)
        {
            node_t *prev = deque_prev(current);

            const house_t *first = deque_get_house(prev);
            const house_t *second = deque_get_house(current);

            if (compare(first, second) > 0)
            {
                if (!deque_swap(prev, current))
                {
                    return false;
                }

                swapped = true;
            }

            current = prev;
        }

        if (!swapped)
        {
            break;
        }

        left = deque_next(left);

        if (left == right)
        {
            break;
        }
    }
    return true;
}