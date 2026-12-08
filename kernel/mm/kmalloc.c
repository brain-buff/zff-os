#include "kmalloc.h"
#include "pmm.h"
#include <stddef.h>

#define MAX_MEM_SIZE 4070
#define PAGE_SIZE 4096 // TODO: import PAGE_SIZE from global constans
#define MINIMAL_BLOCK_SIZE 20

static mem_header *free_memlist_header = NULL;

void *mem_allocator_init() {
  mem_header *page = find_free_mpage();
  if (page == NULL) {
    return NULL;
  }
  page->size = PAGE_SIZE;
  page->prev_block = NULL;
  free_memlist_header = page;
}
// TODO:
// 1) improve kmalloc (remove 4096bytes limit)
// 2) add MAGIC_NUMBER in order to catch bugs
void *kmalloc(unsigned int size) {
  if (free_memlist_header == NULL) {
    return NULL;
  }

  size = sizeof(mem_header) + size;

  if (size + MINIMAL_BLOCK_SIZE > MAX_MEM_SIZE) {
    return NULL;
  }
  mem_header *finded_block = NULL;
  mem_header *prev_block = free_memlist_header;

  do {
    if (prev_block->size >= size + MINIMAL_BLOCK_SIZE) {
      finded_block = prev_block;
      break;
    }
    prev_block = free_memlist_header->prev_block;

  } while (prev_block != NULL);

  mem_header *new_block =
      (mem_header *)(((char *)finded_block + finded_block->size) - size);
  new_block->size = size;

  finded_block->size -= new_block->size;

  return ((char *)new_block + sizeof(mem_header));
}

void mem_free(void *ptr) {
  mem_header *mem_block = (mem_header *)((char *)ptr - sizeof(mem_header));
  mem_block->prev_block = free_memlist_header;
  free_memlist_header = mem_block;
}

mem_header *get_current_header() { return free_memlist_header; }
