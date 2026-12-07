#include "sort.h"

static bool move_pass(deque_t *source, deque_t *target, compare_func_t compare, bool forward, bool *swapped)
{
    house_t *current = forward ? deque_take_front(source) : deque_take_back(source);
    *swapped = false;

    while (deque_size(source) > 0)
    {
        house_t *next = forward ? deque_take_front(source) : deque_take_back(source);
        house_t *ready = current;
        int result = compare(current, next);

        if ((forward && result > 0) || (!forward && result < 0))
        {
            ready = next;
            *swapped = true;
        }
        else
        {
            current = next;
        }

        bool added = forward ? deque_push_back(target, ready) : deque_push_front(target, ready);

        if (!added)
        {
            house_destroy(ready);
            house_destroy(current);
            return false;
        }
    }

    bool added = forward ? deque_push_back(target, current) : deque_push_front(target, current);

    if (!added)
    {
        house_destroy(current);
        return false;
    }

    return true;
}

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

    deque_t *other = deque_create();

    if (other == NULL)
    {
        return false;
    }

    bool forward_swapped = true;
    bool backward_swapped = true;

    while (forward_swapped && backward_swapped)
    {
        if (!move_pass(deque, other, compare, true, &forward_swapped) || !move_pass(other, deque, compare, false, &backward_swapped))
        {
            deque_destroy(other);
            return false;
        }
    }

    deque_destroy(other);
    return true;
}