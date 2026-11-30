#include "deque.h"

#include <stdlib.h>

typedef struct Node
{
    house_t *house;
    struct Node *next;
    struct Node *prev;
} node_t;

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

    node_t *current = deque->head;

    while (current != NULL)
    {
        node_t *next = current->next;
        house_destroy(current->house);
        free(current);
        current = next;
    }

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

bool deque_pop_back(deque_t *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return false;
    }

    node_t *current = deque->tail;
    house_destroy(current->house);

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

    return true;
}

bool deque_pop_front(deque_t *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return false;
    }

    node_t *current = deque->head;
    house_destroy(current->house);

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