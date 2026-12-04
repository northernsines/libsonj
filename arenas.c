#include "arenas.h"
#include <stdint.h>
#include <stdlib.h>

static inline size_t allign8(size_t bytes) { 
    return (bytes%8) ? (bytes - (bytes%8)) + 8 : bytes;
}

Arena* arenaCreate(size_t starting_size) {
    Arena* a = malloc(sizeof(Arena));
    if(a == NULL) return NULL;
    a->ptr = malloc(allign8(starting_size));
    if(a->ptr == NULL) {
        free(a);
        return NULL;
    }
    a->cap = starting_size;
    a->len = 0;
    a->next = NULL;
    return a;
}

void* arenaAlloc(size_t bytes, Arena* arena) {
    if(arena == NULL) return NULL;
    if(bytes > ((SIZE_MAX/2) - 8)) return NULL;
    while(arena->next != NULL) {
        if((arena->cap - arena->len >= allign8(bytes))) break; 
        arena = arena->next;
    }
    if(arena->len == 0) {
        if(allign8(bytes) <= arena->cap) {
            arena->len += allign8(bytes);
            return arena->ptr;
        }
        else {
            size_t cap = allign8(bytes * 2);
            arena->ptr = realloc(arena->ptr, cap);
            if(arena->ptr == NULL) return NULL;
            arena->cap = cap;
            arena->len += allign8(bytes);
            return arena->ptr;
        }
    } else {
        if(allign8(bytes) <= (arena->cap - arena->len)) {
            size_t len = allign8(bytes);
            void* p = (char*)arena->ptr + arena->len;
            arena->len += len;
            return p;
        }
        else {
            size_t len = allign8((arena->cap > bytes) ? arena->cap : bytes);
            Arena* new = arenaCreate(len);
            if(new == NULL) return NULL;
            arena->next = new;
            new->len += allign8(bytes);
            return new->ptr;
        }
    }
}

void arenaReset(Arena* arena) {
    while(arena != NULL)
    {
        arena->len = 0;
        arena = arena->next;
    }
}

void arenaDestroy(Arena* arena) {
    while(arena != NULL)
    {
        Arena* next = arena->next;
        if(arena->ptr != NULL) free(arena->ptr);
        free(arena);
        arena = next;
    }
}

BumpArena* arenaBumpCreate(size_t bytes){
    BumpArena* a = malloc(sizeof(BumpArena));
    if(!a) return NULL;
    a->ptr = malloc(bytes);
    if(!a->ptr) {
        free(a);
        return NULL;
    }
    a->cap = bytes;
    a->len = 0;
    return a;
}

void* arenaBumpAlloc(size_t bytes, BumpArena* arena){
    if(!arena) return NULL;
    if(bytes > (arena->cap - arena->len)) return NULL;
    void* out = (char*)arena->ptr + arena->len;
    arena->len += bytes;
    return out;
}

void arenaBumpDestroy(BumpArena* arena) {
    if(!arena) return;
    if(arena->ptr) free(arena->ptr);
    free(arena);
}