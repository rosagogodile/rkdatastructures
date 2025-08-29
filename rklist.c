#include "rklist.h"

#include <stdlib.h>
#include <string.h> // for memcpy
#include <stdbool.h>

// #include <stdio.h> // here exclusively for testing purposes, can be commented out later

// Static Functions

// function to create a node
// only needed in this file, user should never call this function
static ll_node_t * create_node()
{
    // assigns some memory for a node and initializes its members to be null
    // returns a pointer
    ll_node_t * temp = (ll_node_t *)malloc(sizeof(ll_node_t));
    temp->data = NULL;
    temp->next = NULL;
    temp->prev = NULL;

    return temp;
}

// function to free a node and the data it stores 
// once again, only needs to be called in this file.
static void free_node(ll_node_t * node)
{
    free(node->data);
    free(node);
}

// function to copy data into a node
// same deal
static void copy_data(ll_node_t * node, void * data, size_t data_size)
{
    node->data = malloc(data_size);
    memcpy(node->data, data, data_size);
}

// gets a node from a specified index
static ll_node_t * get_node(rklist_t * list, size_t index)
{
    if (index >= list->len)
    {
        return NULL;
    }

    // if true, iterate from front of list
    // if false, iterate from end of list
    bool iter_from_front = index < ((list->len - 1) >> 1);
    size_t current_index = iter_from_front ? 0 : list->len - 1;

    ll_node_t * it = iter_from_front ? list->head : list->tail;

    while (current_index != index)
    {
        it = iter_from_front ? it->next : it->prev;
        iter_from_front ? current_index++ : current_index--;
    }


    return it;
}

// ------------------------------------------------------------------------------------ //


// function to create a linked list 
rklist_t * RKList_Create_List(size_t data_size)
{
    // assigns some memory for a linked list and initializes its members to appropriate values 
    // returns a pointer
    rklist_t * temp = (rklist_t *)malloc(sizeof(rklist_t));
    temp->head = NULL;
    temp->tail = NULL;

    temp->len = 0;
    temp->data_size = data_size;

    return temp;
}

// inserts an element at the head (front) of the list 
void RKList_Insert_Head(rklist_t * list, void * data)
{
    ll_node_t * new_head = create_node();
    copy_data(new_head, data, list->data_size);

    // empty list case 
    if (list->len == 0)
    {
        list->tail = new_head;
    }
    // at least one item case
    else
    {
        list->head->prev = new_head;
        new_head->next = list->head;
    }

    list->head = new_head;
    list->len++;
}

// inserts an element at the tail (end) of the list
void RKList_Insert_Tail(rklist_t * list, void *data)
{
    ll_node_t * new_tail = create_node();
    copy_data(new_tail, data, list->data_size);

    // empty list case
    if (list->len == 0)
    {
        list->head = new_tail;
    }
    // at least one item case
    else
    {
        list->tail->next = new_tail;
        new_tail->prev = list->tail;
    }

    list->tail = new_tail;
    list->len++;
}

// inserts an element at a specified index
void RKList_Insert(rklist_t * list, void * data, size_t index)
{
    // exit function if the index is out of the range of the list 
    if (index > list->len)
        return;

    // call other functions if the user tries to insert something at the head or the tail
    if (index == 0)
    {
        RKList_Insert_Head(list, data);
        return;
    }
    else if (index == list->len)
    {
        RKList_Insert_Tail(list, data);
        return;
    }

    // create new node
    ll_node_t * new_node = create_node();
    copy_data(new_node, data, list->data_size);

    bool iter_from_front = index < ((list->len - 1) >> 1);

    ll_node_t * it = iter_from_front ? get_node(list, index - 1) : get_node(list, index);

    if (iter_from_front)
    {
        new_node->next = it->next;
        new_node->prev = it;

        it->next->prev = new_node;
        it->next = new_node;
    }
    else
    {
        new_node->prev = it->prev;
        new_node->next = it;

        it->prev->next = new_node;
        it->prev = new_node;
    }

    list->len++;
}

// gets an element from a specified index
void * RKList_Get(rklist_t * list, size_t index)
{
    ll_node_t * node_ptr = get_node(list, index);

    if (node_ptr != NULL)
    {
        return node_ptr->data;
    }
    else
    {
        return NULL;
    }
}

// sets the data at a specified index
void RKList_Set(rklist_t * list, void * data, size_t index)
{
    ll_node_t * node_ptr = get_node(list, index);
    if (node_ptr != NULL)
    {
        free(node_ptr->data);
        node_ptr->data = NULL;
        copy_data(node_ptr, data, list->data_size);
    }
}

// removes the element at a specified index
void RKList_Remove(rklist_t * list, size_t index)
{
    // exit function if the index is out of the range of the list 
    if (index >= list->len)
        return;

    // front of list case
    if (index == 0)
    {
        ll_node_t * temp = list->head;
        list->head = list->head->next;

        free_node(temp);
    }
    // end of list case
    else if (index == list->len - 1)
    {
        ll_node_t * temp = list->tail;
        list->tail = list->tail->prev;

        free_node(temp);
    }
    // all other positions!
    else
    {
        ll_node_t * temp = get_node(list, index);

        // ew
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        free_node(temp);
    }

    list->len--;
}

// remove an element and return its value
// the value of the data is copied in memory, so any data returned by this function will need to be freed to prevent a leak
void * RKList_Pop(rklist_t * list, size_t index)
{
    void * data = malloc(list->data_size);
    memcpy(data, RKList_Get(list, index), list->data_size);
    RKList_Remove(list, index);
    return data;
}

// remove all elements in the list 
void RKList_Empty(rklist_t * list)
{
    while (list->len > 0)
    {
        RKList_Remove(list, 0);
    }
}

// remove all elements in the list and then free the memory for the list
// has to be a pointer to the list pointer in order for the pointer to actually be free-ed
void RKList_Free(rklist_t ** list)
{
    RKList_Empty(*list);
    free(*list);
    *list = NULL;
}