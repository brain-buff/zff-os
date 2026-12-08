typedef struct mem_header {
  struct mem_header *prev_block;
  unsigned int size;
} mem_header;

mem_header *get_current_header();
void *mem_allocator_init();
void *kmalloc(unsigned int size);
void mem_free(void *ptr);
