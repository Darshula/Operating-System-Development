#ifndef H_MALLOC
#define H_MALLOC

#include <barelib.h>

#define M_FREE 0 /* Macro indicating a block of memory is free */
#define M_USED 1 /* Macro indicating a block of memory is used */

/* 'alloc_t' structs contain the necessary state for tracking *
 * blocks of memory allocated to processes or free.           */
typedef struct _alloc {
  uint64 size;         /* Size of the block of memory */
  char state;          /* State: free or allocated */
  struct _alloc *next; /* Pointer to the next block of memory */
} alloc_t;

/* Memory management prototypes */
void init_heap(void);      /* Initialize heap and freelist */
void *malloc(uint64 size); /* Allocate a block of memory */
void free(void *addr);     /* Free a block of memory */

#endif
