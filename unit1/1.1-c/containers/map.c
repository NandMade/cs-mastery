#include "map.h"
#include "../arena/arena.h"
#include <hash.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define SLOT_SIZE 8

typedef struct MapEntry {
    char *key;
    int value;
} MapEntry;

typedef MapEntry Slot[SLOT_SIZE];

struct Map {
    size_t length;
    size_t dead;
    size_t capacity;
    union {
        MapEntry *entries;
        Slot *slots;
    };
};

static char TOMBSTONE = 0;
static char *TOMBSTONE_KEY = &TOMBSTONE;
static size_t initial_capacity = 16;

Map *map_create(void) {
    Map *new = malloc(sizeof(Map));

    if (new == NULL) return NULL;

    new->entries = calloc(initial_capacity, sizeof(Slot));

    if (new->entries == NULL) 
    {
        free(new);

        return NULL;
    }

    new->capacity = initial_capacity;
    new->length = 0;
    new->dead = 0;

    if (new->entries == NULL) return NULL;

    return new;
}

void map_destroy(Map *m) {
    for (size_t i = 0; i < m->capacity * SLOT_SIZE; i++)
    {
        MapEntry *entry = m->entries + i;

        if (entry->key != NULL && entry->key != TOMBSTONE_KEY)
        {
            free(entry->key);
        }
    }

    free(m->entries);
    free(m);
}

size_t map_len(const Map *m) {
    return m->length;
}

static bool slot_put(Map *m, MapEntry *entries, size_t capacity, MapEntry *entry)
{
        int hash = string_hash_fnva1(entry->key);
        size_t slot_index = hash & (capacity - 1);
        size_t starting_index = slot_index * SLOT_SIZE;
        size_t current_index = starting_index;
        size_t wrap_around_index = capacity * SLOT_SIZE;
        size_t tombstone_index = SIZE_MAX;

        do
        {
            MapEntry *current_entry = entries + current_index;

            if (current_entry->key == NULL)
            {
                if (tombstone_index != SIZE_MAX)
                {
                    entries[tombstone_index] = *entry;
                    
                    if (m->entries == entries)
                    {
                        m->length++;
                        m->dead--;
                    }
                    
                    return true;
                }

                entries[current_index] = *entry;

                if (m->entries == entries)
                {
                    m->length++;
                }

                return true;
            }

            if (current_entry->key != TOMBSTONE_KEY && !strcmp(current_entry->key, entry->key))
            {
                if (current_entry->key != entry->key) 
                {
                    free(entry->key);
                }

                current_entry->value = entry->value;
                
                return true;
            }

            if (current_entry->key == TOMBSTONE_KEY && tombstone_index == SIZE_MAX) tombstone_index = current_index;
            
            if (current_index + 1 == wrap_around_index)
            {
                current_index = 0;
            }
            else 
            {
                current_index++;
            }
        } while (current_index != starting_index);
        
        return false;
}

static bool map_grow(Map *m) {
    if (!(SIZE_MAX / 2 > m->capacity)) return false;
    
    size_t new_capacity = m->capacity * 2;
    void *new_slots = calloc(new_capacity, sizeof(Slot));

    if (new_slots == NULL) return false;
    
    for (size_t e = 0; e < m->capacity * SLOT_SIZE; e++)
    {
        MapEntry *entry = m->entries + e;

        if (entry->key == NULL || entry->key == TOMBSTONE_KEY) continue;

        if (!slot_put(m, new_slots, new_capacity, entry))
        {
            free(new_slots);

            return false;
        } 
    }

    m->capacity = new_capacity;
    free(m->slots);
    m->slots = new_slots;
    m->dead = 0;

    return true;
}

bool map_put(Map *m, const char *key, int value) {
    double load = (double)(m->length + m->dead + 1)/(m->capacity * SLOT_SIZE);

    if (load > 0.75f)
    {
        map_grow(m);
    }

    size_t length = strlen(key);
    char *key_copy = malloc(length + 1);

    if (key_copy == NULL) return false;

    memcpy(key_copy, key, length + 1);
    
    if (!slot_put(m, m->entries, m->capacity, &(MapEntry){ .key = key_copy, .value = value })) 
    {
        free(key_copy);

        return false;
    }

    return true;
}

static bool map_get_index(const Map *m, const char *key, size_t *index) {
    uint64_t hash = string_hash_fnva1(key);
    size_t slot_index = hash & (m->capacity - 1);
    size_t starting_index = slot_index * SLOT_SIZE;
    size_t current_index = starting_index;
    size_t wrap_around_index = m->capacity * SLOT_SIZE;

    do
    {
        MapEntry *entry = m->entries + current_index;
        
        if (entry->key == NULL)
        {
            return false;
        }

        if (entry->key != TOMBSTONE_KEY && !strcmp(entry->key, key))
        {
            *index = current_index;

            return true;
        }

        if (current_index + 1 == wrap_around_index)
        {
            current_index = 0;
        }
        else 
        {
            current_index++;
        }
    } while (current_index != starting_index);
    
    return false;
}

bool map_get(const Map *m, const char *key, int *out) {
    size_t index;

    if (!map_get_index(m, key, &index)) return false;
    
    *out = m->entries[index].value;

    return true;
}

bool map_remove(Map *m, const char *key) {
    size_t index;

    if (!map_get_index(m, key, &index)) return false;

    MapEntry *entry = m->entries + index;
    free(entry->key);
    entry->key = TOMBSTONE_KEY;
    m->dead++;
    m->length--;

    return true;
}
