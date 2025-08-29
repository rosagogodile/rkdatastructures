/* Rosa Knowles
 * 8/28/2025
 * Generic Doubly Linked List
 */


#ifndef RKLIST_H
#define RKLIST_H

#include <stdlib.h>

/** STRUCT DEFINITIONS **/

// linked list node
// `data` stores the memory address of some data of a size determined by the linked list struct
// `next` stores a pointer to the next node in the list
// `prev` stores a pointer to the previous node in the list
typedef struct ll_node_s
{
    void * data;

    struct ll_node_s * next;
    struct ll_node_s * prev;
} ll_node_t;

// linked list struct 
// `head` stores the node at the front of the list 
// `tail` stores the node at the end of the list 
// `len` stores the number of nodes in the list 
// `data_size` stores the size of data stores in the list, in bytes
typedef struct rklist_s
{
    ll_node_t * head;
    ll_node_t * tail;

    size_t len;
    size_t data_size;
} rklist_t;


/** FUNCTION DECLARATIONS **/

// Function to initialize a linked list struct:
rklist_t * RKList_Create_List(size_t data_size);

// Functions to insert elements:
void RKList_Insert_Head(rklist_t * list, void * data);
void RKList_Insert_Tail(rklist_t * list, void * data);
void RKList_Insert(rklist_t * list, void * data, size_t index);

// Functions to retrieve and modify data:
void * RKList_Get(rklist_t * list, size_t index);
void RKList_Set(rklist_t * list, void * data, size_t index);

// Function to remove an element:
void RKList_Remove(rklist_t * list, size_t index);

// Function to remove an element and return its value: 
// NOTE: Any element returned from this is created with malloc and needs to be freed.
void * RKList_Pop(rklist_t * list, size_t index);

// Functions to empty a list:
void RKList_Empty(rklist_t * list);
void RKList_Free(rklist_t ** list);

#endif