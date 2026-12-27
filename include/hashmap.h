#pragma once

#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAP_INITIAL_CAP 16
#define MAP_LOAD_FACTOR 0.75

typedef struct MapNode {
    char* key;
    char* value;
    struct MapNode* next;
} MapNode;

typedef struct {
    MapNode** buckets;
    size_t capacity;
    size_t size;
} HashMap;

static inline unsigned long hash_str_djb2(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

static inline HashMap* hashmap_create() {
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    if (!map) return NULL;

    map->capacity = MAP_INITIAL_CAP;
    map->size = 0;
    map->buckets = (MapNode**)calloc(map->capacity, sizeof(MapNode*));
    if (!map->buckets) {
        free(map);
        return NULL;
    }
    return map;
}

static inline bool hashmap_resize(HashMap* map) {
    size_t new_cap = map->capacity * 2;
    MapNode** new_buckets = (MapNode**)calloc(new_cap, sizeof(MapNode*));
    if (!new_buckets) return false;

    for (size_t i = 0; i < map->capacity; i++) {
        MapNode *curr = map->buckets[i];
        while (curr) {
            MapNode *next = curr->next;
            size_t idx = hash_str_djb2(curr->key) & (new_cap - 1);

            curr->next = new_buckets[idx];
            new_buckets[idx] = curr;
            curr = next;
        }
    }

    free(map->buckets);
    map->buckets = new_buckets;
    map->capacity = new_cap;
    return true;
}

static inline bool hashmap_set(HashMap* map, const char *key, const char* value) {
    if (!map || !key || !value || map->capacity == 0) return false;

    if ((double)(map->size + 1) / map->capacity >= MAP_LOAD_FACTOR) {
        if (!hashmap_resize(map)) return false;
    }

    size_t idx = hash_str_djb2(key) & (map->capacity - 1);
    MapNode* curr = map->buckets[idx];

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            char* new_val = strdup(value);
            if (!new_val) return false;
            free(curr->value);
            curr->value = new_val;
            return true;
        }
        curr = curr->next;
    }

    MapNode* node = (MapNode*)malloc(sizeof(MapNode));
    if (!node) return false;

    node->key = strdup(key);
    node->value = strdup(value);
    if (!node->key || !node->value) {
        free(node->key);
        free(node->value);
        free(node);
        return false;
    }
    node->next = map->buckets[idx];
    map->buckets[idx] = node;
    map->size++;
    return true;
}

static inline const char* hashmap_get(HashMap* map, const char* key) {
    if (!map || !key) return NULL;

    size_t idx = hash_str_djb2(key) & (map->capacity - 1);
    MapNode* curr = map->buckets[idx];
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            return curr->value;
        }
        curr = curr->next;
    }

    return NULL;
}

static inline void hashmap_free(HashMap* map) {
    if (!map) {
        return;
    }

    for (size_t i = 0; i < map->capacity; i++) {
        MapNode* node = map->buckets[i];
        while (node) {
            MapNode* next = node->next;
            free(node->key);
            free(node->value);
            free(node);
            node = next;
        }
    }

    free(map->buckets);
    free(map);
}
