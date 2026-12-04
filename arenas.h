#ifndef ARENAS
#define ARENAS

#include <stddef.h>

typedef struct __Arena{
    struct __Arena* next;
    void* ptr;
    size_t len;
    size_t cap;
}Arena;

typedef struct {
    void* ptr;
    size_t len;
    size_t cap;
}BumpArena;

//chained arena that doubles in size at minimum for each
//reallocation for lowest amortized cost, with a starting block size
//provided in bytes. if unsure of starting size, use 4096.
//returns null on fail
Arena* arenaCreate(size_t starting_size);
//returns null on fail
void* arenaAlloc(size_t bytes, Arena* arena);
//fully tears down an arena and frees it
void arenaDestroy(Arena* arena);
//frees the memory inside an arena for re-use while keeping the arena itself
void arenaReset(Arena* arena);

//fixed-size arena, for grabbing a large chunk of memory upfront
BumpArena* arenaBumpCreate(size_t bytes);
//returns null on fail
void* arenaBumpAlloc(size_t bytes, BumpArena* arena);
//frees the entire arena
void arenaBumpDestroy(BumpArena* arena);

#endif