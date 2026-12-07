#include "sort.h"

static bool move_pass(deque_t *source, deque_t *target, compare_func_t compare, bool forward)
{
    bool swapped = false;
    deque_move_end(source, target, forward, !forward);

    while (deque_size(source) > 0)
    {
        const house_t *current = forward ? deque_back(target) : deque_front(target);
        const house_t *next = forward ? deque_front(source) : deque_back(source);
        int result = compare(current, next);

        if ((forward && result > 0) || (!forward && result < 0))
        {
            deque_swap_ends(target, source, !forward, forward);
            swapped = true;
        }

        deque_move_end(source, target, forward, !forward);
    }

    return swapped;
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

    bool forward_swapped;
    bool backward_swapped;

    do
    {
        forward_swapped = move_pass(deque, other, compare, true);
        backward_swapped = move_pass(other, deque, compare, false);
    } while (forward_swapped && backward_swapped);

    deque_destroy(other);
    return true;
}

static void move_all(deque_t *source, deque_t *target)
{
    while (deque_size(source) > 0)
    {
        deque_move_end(source, target, true, false);
    }
}

static const house_t *find_pivot(deque_t *deque)
{
    size_t size = deque_size(deque);
    const house_t *pivot = NULL;

    for (size_t i = 0; i < size; i++)
    {
        if (i == (size - 1) / 2)
        {
            pivot = deque_front(deque);
        }

        deque_move_end(deque, deque, true, false);
    }

    return pivot;
}

static void split(deque_t *deque, deque_t *left, deque_t *right, compare_func_t compare)
{
    const house_t *pivot = find_pivot(deque);

    while (deque_size(deque) > 1)
    {
        while (deque_size(deque) > 1 && compare(deque_front(deque), pivot) < 0)
        {
            deque_move_end(deque, left, true, false);
        }

        while (deque_size(deque) > 1 && compare(deque_back(deque), pivot) > 0)
        {
            deque_move_end(deque, right, false, true);
        }

        if (deque_size(deque) > 1)
        {
            deque_swap_ends(deque, deque, true, false);
            deque_move_end(deque, left, true, false);
            deque_move_end(deque, right, false, true);
        }
    }

    if (deque_size(deque) == 1)
    {
        if (deque_size(right) == 0 || (deque_size(left) > 0 && compare(deque_front(deque), pivot) > 0))
        {
            deque_move_end(deque, right, true, true);
        }
        else
        {
            deque_move_end(deque, left, true, false);
        }
    }
}

bool quick_sort(deque_t *deque, compare_func_t compare)
{
    if (deque == NULL || compare == NULL)
    {
        return false;
    }

    if (deque_size(deque) < 2)
    {
        return true;
    }

    deque_t *left = deque_create();
    deque_t *right = deque_create();

    if (left == NULL || right == NULL)
    {
        deque_destroy(left);
        deque_destroy(right);
        return false;
    }

    split(deque, left, right, compare);
    bool success = quick_sort(left, compare) && quick_sort(right, compare);

    move_all(left, deque);
    move_all(right, deque);
    deque_destroy(left);
    deque_destroy(right);
    return success;
}
