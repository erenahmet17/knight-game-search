#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "data_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define HASH_TABLE_BASED_SIZE 269
#define HASH_TABLE_INCREASING_RATE 70
#define MAX_KEY_SIZE 6


typedef struct {
    int size;
    int count;
    char** State_Key; 
} Hash_Table;



void Generate_HashTable_Key(const State *const state, char* key);


Hash_Table* New_Hash_Table(const int size);
void Resize_Hash_Table(Hash_Table *ht, const int size);
void Delete_Hash_Table(Hash_Table *ht);
void ht_insert(Hash_Table *ht, const State *const state);
void ht_insert_key(Hash_Table *ht, const char *key);
int ht_search(Hash_Table *ht, const State *const state);
void Show_Hash_Table(Hash_Table *ht);



