#include "deque.h"

#include <stdlib.h>

struct Node
{
    house_t *house;
    node_t *next;
    node_t *prev;
};

struct Deque
{
    node_t *head;
    node_t *tail;
    size_t size;
};

deque_t *deque_create(void)
{
    deque_t *deque = malloc(sizeof(deque_t));

    if (deque == NULL)
    {
        return NULL;
    }

    deque->head = NULL;
    deque->tail = NULL;
    deque->size = 0;

    return deque;
}

void deque_destroy(deque_t *deque)
{
    if (deque == NULL)
    {
        return;
    }

    deque_clear(deque);

    free(deque);
}

bool deque_push_back(deque_t *deque, house_t *house)
{
    if (deque == NULL || house == NULL)
    {
        return false;
    }

    node_t *current = deque->tail;
    node_t *new_node = malloc(sizeof(node_t));

    if (new_node == NULL)
    {
        return false;
    }

    if (!house_set_owned(house))
    {
        free(new_node);
        return false;
    }

    if (deque->tail == NULL)
    {
        deque->head = new_node;
        deque->tail = new_node;
        new_node->prev = NULL;
        new_node->next = NULL;
    }
    else
    {
        current->next = new_node;
        new_node->prev = current;
        new_node->next = NULL;
    }
    new_node->house = house;

    deque->tail = new_node;

    deque->size++;

    return true;
}

bool deque_push_front(deque_t *deque, house_t *house)
{
    if (deque == NULL || house == NULL)
    {
        return false;
    }

    node_t *current = deque->head;
    node_t *new_node = malloc(sizeof(node_t));

    if (new_node == NULL)
    {
        return false;
    }

    if (!house_set_owned(house))
    {
        free(new_node);
        return false;
    }

    if (deque->head == NULL)
    {
        deque->head = new_node;
        deque->tail = new_node;
        new_node->prev = NULL;
        new_node->next = NULL;
    }
    else
    {
        current->prev = new_node;
        new_node->next = current;
        new_node->prev = NULL;
    }
    new_node->house = house;

    deque->head = new_node;

    deque->size++;

    return true;
}

house_t *deque_take_back(deque_t *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return NULL;
    }

    node_t *current = deque->tail;
    house_t *house = current->house;
    house_release(house);

    node_t *new_last = current->prev;

    free(current);

    if (new_last == NULL)
    {
        deque->head = NULL;
    }
    else
    {
        new_last->next = NULL;
    }

    deque->tail = new_last;

    deque->size--;

    return house;
}

bool deque_pop_back(deque_t *deque)
{
    house_t *house = deque_take_back(deque);

    if (house == NULL)
    {
        return false;
    }

    house_destroy(house);
    return true;
}

house_t *deque_take_front(deque_t *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return NULL;
    }

    node_t *current = deque->head;
    house_t *house = current->house;
    house_release(house);

    node_t *new_first = current->next;

    free(current);

    if (new_first == NULL)
    {
        deque->tail = NULL;
    }
    else
    {
        new_first->prev = NULL;
    }

    deque->head = new_first;

    deque->size--;

    return house;
}

bool deque_pop_front(deque_t *deque)
{
    house_t *house = deque_take_front(deque);

    if (house == NULL)
    {
        return false;
    }

    house_destroy(house);
    return true;
}

size_t deque_size(const deque_t *deque)
{
    if (deque == NULL)
    {
        return 0;
    }
    return deque->size;
}

node_t *deque_begin(const deque_t *deque)
{
    if (deque == NULL)
    {
        return NULL;
    }

    return deque->head;
}

node_t *deque_end(const deque_t *deque)
{
    if (deque == NULL)
    {
        return NULL;
    }

    return deque->tail;
}

node_t *deque_next(const node_t *node)
{
    if (node == NULL)
    {
        return NULL;
    }

    return node->next;
}

node_t *deque_prev(const node_t *node)
{
    if (node == NULL)
    {
        return NULL;
    }

    return node->prev;
}

const house_t *deque_get_house(const node_t *node)
{
    if (node == NULL)
    {
        return NULL;
    }

    return node->house;
}

node_t *deque_get(const deque_t *deque, size_t index)
{
    if (deque == NULL)
    {
        return NULL;
    }

    if (index >= deque->size)
    {
        return NULL;
    }

    if (index < deque->size / 2)
    {
        node_t *current = deque_begin(deque);

        for (size_t i = 0; i < index; i++)
        {
            current = deque_next(current);
        }

        return current;
    }
    else
    {
        node_t *current = deque_end(deque);

        for (size_t i = deque->size - 1; i > index; i--)
        {
            current = deque_prev(current);
        }

        return current;
    }
}

bool deque_swap(node_t *first, node_t *second)
{
    if (first == NULL || second == NULL)
    {
        return false;
    }

    house_t *temp = first->house;
    first->house = second->house;
    second->house = temp;

    return true;
}

bool deque_insert(deque_t *deque, house_t *house, size_t index)
{
    if (deque == NULL || house == NULL || index > deque->size)
    {
        return false;
    }

    if (index == 0)
    {
        return deque_push_front(deque, house);
    }

    if (index == deque->size)
    {
        return deque_push_back(deque, house);
    }

    node_t *current = deque_get(deque, index);

    node_t *new_node = malloc(sizeof(node_t));

    if (new_node == NULL)
    {
        return false;
    }

    if (!house_set_owned(house))
    {
        free(new_node);
        return false;
    }

    new_node->next = current;
    new_node->prev = current->prev;
    new_node->house = house;

    current->prev->next = new_node;
    current->prev = new_node;

    deque->size++;

    return true;
}

bool deque_remove(deque_t *deque, size_t index)
{
    if (deque == NULL || index >= deque->size)
    {
        return false;
    }

    if (index == 0)
    {
        return deque_pop_front(deque);
    }

    if (index == deque->size - 1)
    {
        return deque_pop_back(deque);
    }

    node_t *current = deque_get(deque, index);

    current->prev->next = current->next;
    current->next->prev = current->prev;

    house_destroy(current->house);

    free(current);

    deque->size--;

    return true;
}

void deque_clear(deque_t *deque)
{
    if (deque == NULL)
    {
        return;
    }

    while (deque->size > 0)
    {
        deque_pop_front(deque);
    }
}

deque_t *deque_from_array(house_t *const *array, size_t size)
{
    if (array == NULL && size != 0)
    {
        return NULL;
    }

    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        return NULL;
    }

    for (size_t i = 0; i < size; i++)
    {
        house_t *cloned_house = house_clone(array[i]);

        if (cloned_house == NULL)
        {
            deque_destroy(deque);
            return NULL;
        }

        if (!deque_push_back(deque, cloned_house))
        {
            house_destroy(cloned_house);
            deque_destroy(deque);
            return NULL;
        }
    }
    return deque;
}

house_t **deque_to_array(const deque_t *deque)
{
    if (deque == NULL || deque->size == 0)
    {
        return NULL;
    }

    house_t **array = malloc(deque->size * sizeof(house_t *));

    if (array == NULL)
    {
        return NULL;
    }

    node_t *current = deque_begin(deque);

    for (size_t i = 0; i < deque->size; i++)
    {
        array[i] = house_clone(current->house);
        if (array[i] == NULL)
        {
            for (size_t j = 0; j < i; j++)
            {
                house_destroy(array[j]);
            }

            free(array);
            return NULL;
        }

        current = deque_next(current);
    }

    return array;
}

const house_t *deque_front(const deque_t *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return NULL;
    }

    return deque->head->house;
}

const house_t *deque_back(const deque_t *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return NULL;
    }

    return deque->tail->house;
}

deque_t *deque_clone(const deque_t *deque)
{
    if (deque == NULL)
    {
        return NULL;
    }

    deque_t *copy = deque_create();

    if (copy == NULL)
    {
        return NULL;
    }

    for (node_t *current = deque->head; current != NULL; current = current->next)
    {
        house_t *house = house_clone(current->house);

        if (house == NULL || !deque_push_back(copy, house))
        {
            house_destroy(house);
            deque_destroy(copy);
            return NULL;
        }
    }

    return copy;
}

bool deque_move_end(deque_t *source, deque_t *target, bool from_front, bool to_front)
{
    if (source == NULL || target == NULL || source->size == 0)
    {
        return false;
    }

    node_t *node = from_front ? source->head : source->tail;

    if (node->prev != NULL)
    {
        node->prev->next = node->next;
    }
    else
    {
        source->head = node->next;
    }

    if (node->next != NULL)
    {
        node->next->prev = node->prev;
    }
    else
    {
        source->tail = node->prev;
    }

    source->size--;
    node->prev = NULL;
    node->next = NULL;

    if (target->size == 0)
    {
        target->head = node;
        target->tail = node;
    }
    else if (to_front)
    {
        node->next = target->head;
        target->head->prev = node;
        target->head = node;
    }
    else
    {
        node->prev = target->tail;
        target->tail->next = node;
        target->tail = node;
    }

    target->size++;
    return true;
}

bool deque_swap_ends(deque_t *first, deque_t *second, bool first_front, bool second_front)
{
    if (first == NULL || second == NULL || first->size == 0 || second->size == 0)
    {
        return false;
    }

    node_t *a = first_front ? first->head : first->tail;
    node_t *b = second_front ? second->head : second->tail;
    return deque_swap(a, b);
}
