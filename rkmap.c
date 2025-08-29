#include "rkmap.h"

#include <stdint.h>
#include <string.h>

#include <stdio.h> // here exclusively for testing purposes, can be commented out later

// the size of buckets when being created
#define DEFAULT_STARTING_BUCKETS 3

// Static Functions 

// implementation of the djb2 hash function
// http://www.cse.yorku.ca/~oz/hash.html
// i heard this function was good, but i may end up writing my own hash function eventually for fun
static uint32_t hash(char * str)
{
    uint32_t hash = 5381;
    int c;

    // pointer arithmetic!?
    while (c = *str++)
    {
        // could also be written as `(hash * 33) + c`
        // (hash << 5) == hash * 32
        hash = (hash << 5) + hash + c;
    }
    return hash;
}

// creates a hash pair with empty fields
// static hash_pair_t create_hashpair()
// {
//     hash_pair_t temp;
//     temp.key = NULL;
//     temp.value = NULL;
//     return temp;
// }

// ---------------------------------------------------------------------------------------- //

// allocate memory for a new hashmap 
// allocates memory for the buckets too 
rkmap_t * RKMap_Create_Map(size_t value_size, size_t num_buckets)
{
    rkmap_t * temp = (rkmap_t *)malloc(sizeof(rkmap_t));
    temp->len = 0;
    temp->num_buckets = num_buckets;
    temp->value_size = value_size;

    // idfk
    temp->buckets = (hash_pair_t **)malloc(sizeof(hash_pair_t *) * num_buckets);
    // initializes all bucket sizes to 0
    temp->bucket_sizes = (size_t *)calloc(num_buckets, sizeof(size_t));
    for (int i = 0; i < num_buckets; ++i)
    {
        temp->buckets[i] = (hash_pair_t *)malloc(sizeof(hash_pair_t) * DEFAULT_STARTING_BUCKETS);
    }
    // the destructor for this struct is gonna be so gross to write :sob: 

    return temp;
}

void RKMap_Set(rkmap_t * map, char * key, void * value, size_t key_len)
{
    // get hash index
    // gets a value between 0 and (`num_buckets` - 1)
    uint32_t index = hash(key) % map->num_buckets;
    // if `bucket_index` == -1, key is not in map
    int bucket_index = -1;

    // finds the index of the key if it is in the map
    for (int i = 0; i < map->bucket_sizes[index]; ++i)
    {
        if (strcmp(key, map->buckets[index][i].key) == 0)
        {
            bucket_index = i;
        }        
    }
    
    if (bucket_index == -1)
    {
        /** CASE 1: `key` not currently in hashmap **/

        printf("%d\n", index);

        // reallocates memory if the bucket is too small to hold everything
        if (map->bucket_sizes[index] >= DEFAULT_STARTING_BUCKETS)
        {
            // reallocate memory
            map->buckets[index] = (hash_pair_t *)realloc(map->buckets[index], sizeof(hash_pair_t) * (map->bucket_sizes[index] + 1));
        }

        size_t bucket_index = map->bucket_sizes[index];

        // map->buckets[index][bucket_index] = create_hashpair();

        // inserts the key into the key value pair
        map->buckets[index][bucket_index].key = (char *)malloc(sizeof(char) * key_len);
        strcpy(map->buckets[index][bucket_index].key, key);
        // inserts the value into the key value pair 
        map->buckets[index][bucket_index].value = malloc(map->value_size);
        memcpy(map->buckets[index][bucket_index].value, value, map->value_size);

        map->bucket_sizes[index]++;
        map->len++;

    }
    else
    {
        /** CASE 2: `key` currently in hashmap **/

        free(map->buckets[index][bucket_index].value);
        map->buckets[index][bucket_index].value = malloc(map->value_size);
        memcpy(map->buckets[index][bucket_index].value, value, map->value_size);
    }



}

void * RKMap_Get(rkmap_t * map, char * key)
{
    uint32_t index = hash(key) % map->num_buckets;

    int bucket_index = -1;

    // find key in bucket
    for (int i = 0; i < map->bucket_sizes[index]; ++i)
    {
        if (strcmp(key, map->buckets[index][i].key) == 0)
        {
            bucket_index = i;
        }
    }

    // if key not found, return null
    // else, return the value at the key
    return (bucket_index == -1) ? NULL : map->buckets[index][bucket_index].value;
}

void RKMap_Remove(rkmap_t * map, char * key)
{
    uint32_t index = hash(key) % map->num_buckets;

    int bucket_index = -1;

    // find key in bucket
    for (int i = 0; i < map->bucket_sizes[index]; ++i)
    {
        if (strcmp(key, map->buckets[index][i].key) == 0)
        {
            bucket_index = i;
        }
    }
    
    // if key is not in map, exit function
    if (bucket_index == -1)
        return;

    hash_pair_t * new_bucket = (hash_pair_t *)malloc(sizeof(hash_pair_t) * (map->bucket_sizes[index] - 1));

    size_t current_index = 0;

    // I HAVE NO FUCKING CLUE IF THIS WORKS 
    // copy memory and exclude the element we want to delete
    for (size_t i = 0; i < map->bucket_sizes[index]; ++i)
    {
        if (i != bucket_index)
        {
            // inserts the key into the key value pair
            new_bucket[current_index].key = malloc(sizeof(char) * sizeof(map->buckets[index][i].key));
            strcpy(new_bucket[current_index].key, map->buckets[index][i].key);
            // inserts the value into the key value pair
            new_bucket[current_index].value = malloc(map->value_size);
            memcpy(new_bucket[current_index].value, map->buckets[index][i].value, map->value_size);
            current_index++;
        }
        // cleanup memory in the old bucket 
        free(map->buckets[index][i].key);
        free(map->buckets[index][i].value);
    }

    map->bucket_sizes[index]--;
    map->len--;

    free(map->buckets[index]);
    map->buckets[index] = new_bucket;

}

void RKMap_Free(rkmap_t * map)
{
    for (size_t i = 0; i < map->len; ++i)
    {
        for (size_t j = 0; j < map->bucket_sizes[i]; ++j)
        {
            free(map->buckets[i][j].key);
            free(map->buckets[i][j].value);
        }
        free(map->buckets[i]);
    }
    free(map->buckets);
    free(map->bucket_sizes);

    free(map);
}