#include "malloc.h"
#include "thread.h"

alloc_t* freelist;

void init_heap(void) {
  freelist = (alloc_t*)&mem_start;

  uint64 initial_size = (uint64)get_stack(NTHREADS) - (uint64)&mem_start - sizeof(alloc_t);

  if (initial_size <= 0) {
    freelist = NULL;
    return;
  }

  freelist->size = initial_size;
  freelist->state = M_FREE;
  freelist->next = NULL;
}

void* malloc(uint64 size) {
  if (size == 0) return NULL;

  alloc_t* current = freelist;
  alloc_t* prev = NULL;

  while (current != NULL) {
    if (current->state == M_FREE && current->size >= size) {
      if (current->size > size + sizeof(alloc_t)) {
        alloc_t* new_block = (alloc_t*)((uint64)current + sizeof(alloc_t) + size);
        new_block->size = current->size - size - sizeof(alloc_t);
        new_block->state = M_FREE;
        new_block->next = current->next;

        current->size = size;
        current->state = M_USED;

        if (prev == NULL) {
          freelist = new_block;
        } else {
          prev->next = new_block;
        }
      } else {
        if (prev == NULL) {
          freelist = current->next;
        } else {
          prev->next = current->next;
        }
        current->state = M_USED;
      }

      return (void*)((uint64)current + sizeof(alloc_t));
    }

    prev = current;
    current = current->next;
  }

  return NULL;
}

void free(void* addr) {
  if (addr == NULL) return;

  alloc_t* block_to_free = (alloc_t*)((uint64)addr - sizeof(alloc_t));
  block_to_free->state = M_FREE;

  alloc_t* current = freelist;
  alloc_t* prev = NULL;

  while (current != NULL && (uint64)current < (uint64)block_to_free) {
    prev = current;
    current = current->next;
  }

  if (prev != NULL && prev->state == M_FREE &&
      (uint64)prev + prev->size + sizeof(alloc_t) == (uint64)block_to_free) {
    prev->size += block_to_free->size + sizeof(alloc_t);
    block_to_free = prev;
  } else {
    block_to_free->next = current;
    if (prev == NULL) {
      freelist = block_to_free;
    } else {
      prev->next = block_to_free;
    }
  }

  if (current != NULL && current->state == M_FREE &&
      (uint64)block_to_free + block_to_free->size + sizeof(alloc_t) == (uint64)current) {
    block_to_free->size += current->size + sizeof(alloc_t);
    block_to_free->next = current->next;
  }
}
