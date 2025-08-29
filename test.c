#include <stdio.h>
#include "rklist.h"
#include "rkmap.h"

int main (int argc, char ** argv)
{
    rkmap_t * test_map = RKMap_Create_Map(sizeof(int), 1);
    int a = 1;
    RKMap_Set(test_map, "abc", &a, 4);
    a = 3;
    RKMap_Set(test_map, "def", &a, 4);
    a = 5;
    RKMap_Set(test_map, "ghi", &a, 4);
    a = 7;
    RKMap_Set(test_map, "def", &a, 4);
    a = 9;
    RKMap_Set(test_map, "jkl", &a, 4);

    RKMap_Remove(test_map, "abc");

    printf("\n%d\n%d\n%d\n",
    //*(int *)RKMap_Get(test_map, "abc"),
    *(int *)RKMap_Get(test_map, "def"),
    *(int *)RKMap_Get(test_map, "ghi"),
    *(int *)RKMap_Get(test_map, "jkl"));

    RKMap_Free(test_map);

    return 0;
}