/* Rosa Knowles
 * 8/28/2025
 * Hash map that takes a string (char *) as a key
 * and a void pointer as the value 
 */

#ifndef RKMAP_H
#define RKMAP_H

#include <stdlib.h>

/** STRUCT DEFINITIONS **/

// node for the hashmap 
// pairs up a key to its value
// `key` stores the key
// `value` stores the value at the key
typedef struct hash_pair_s
{
    char * key;
    void * value;
} hash_pair_t;


// hashmap struct 
// `num_buckets` stores the number of buckets 
// `buckets` is a 2D Array of `hash_pair_t` nodes:
/* buckets[0]   buckets[1]  buckets[2] ...
 * hash of 0    hash of 1   hash of 2  ...
 */
// `value_size` stores the size of the values in the key/value pairs in bytes
// `len` stores the number of key/value pairs 
typedef struct rkmap_s
{
    size_t num_buckets;
    hash_pair_t ** buckets;
    size_t * bucket_sizes;

    size_t value_size;
    size_t len;
} rkmap_t;

/** FUNCTION DECLARATIONS **/

// Function to initialize a Hash Map Struct: 
rkmap_t * RKMap_Create_Map(size_t value_size, size_t num_buckets);

// Function to add a pair to the hash map:
void RKMap_Set(rkmap_t * map, char * key, void * value, size_t key_len);

// Function to retrieve a value from the hash map: 
void * RKMap_Get(rkmap_t * map, char * key);

// Function to remove a key/value pair from the hash map: 
// This function, unfortunately, sucks.
// I did not write this function in a very smart way. I'm sorry. 
void RKMap_Remove(rkmap_t * map, char * key);

// Function to cleanup a map:
void RKMap_Free(rkmap_t * map);

#endif