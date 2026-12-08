#include "pmm.h"
#include <stddef.h>
#define BITSMAP_SIZE (1024 * 256)
#define PAGE_SIZE 4096

extern unsigned char kernel_end[];
static unsigned int *bitsmap = 0;

static multiboot_info_t *mbi;

static void mark_used(unsigned int start, unsigned int end) {
  start &= ~(PAGE_SIZE - 1);

  end = (end + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);

  for (unsigned int addr = start; addr < end; addr += PAGE_SIZE) {
    unsigned int p = addr / PAGE_SIZE;
    bitsmap[p / 32] |= (1u << (p % 32));
  }
}

void pmm_init(multiboot_info_t *mbi_) {
  mbi = mbi_;

  if (mbi->flags & 1 << 6) {
    mmap_entry_t *entry = (mmap_entry_t *)mbi->mmap_addr;
    unsigned int end = mbi->mmap_length + mbi->mmap_addr;

    bitsmap = (unsigned int *)kernel_end;
    for (int i = 0; i < BITSMAP_SIZE; ++i) {
      bitsmap[i] = 0xFFFFFFFF;
    }

    while ((unsigned int)entry < end) {
      if (entry->type == 1) {
        unsigned int start = (unsigned int)entry->addr;
        unsigned int end = (unsigned int)entry->len + start;

        unsigned int n_start = start;
        unsigned int n_end = end;

        if (start % PAGE_SIZE != 0) {
          n_start = start + (PAGE_SIZE - (start % PAGE_SIZE));
        }

        if (end % PAGE_SIZE != 0) {
          n_end = n_end - (end % PAGE_SIZE);
        }
        if (n_end > n_start) {
          for (unsigned int i = n_start; i < n_end; i += PAGE_SIZE) {
            unsigned int p = i / PAGE_SIZE;
            bitsmap[p / 32] &= ~(0b1 << (p % 32));
          }
        }
      }
      entry = (mmap_entry_t *)((unsigned int)entry + entry->size +
                               sizeof(entry->size));
    }
    mark_used(0, PAGE_SIZE);

    mark_used(0, (unsigned int)kernel_end);

    unsigned int bitmap_start = (unsigned int)kernel_end;
    unsigned int bitmap_end =
        bitmap_start + BITSMAP_SIZE * sizeof(unsigned int);

    mark_used(bitmap_start, bitmap_end);
  }
}

void *find_free_mpage() {
  for (unsigned int i = 0; i < BITSMAP_SIZE; ++i) {
    unsigned int region = bitsmap[i];
    for (unsigned int j = 1; j < 33; ++j) {
      unsigned char bit = ((region >> (j - 1)) & 0b1);
      if (bit == 0) {
        unsigned int addr = (i * 32 + (j - 1)) * PAGE_SIZE;

        region |= (1u << (j - 1));

        bitsmap[i] = region;
        return (void *)addr;
      }
    }
  }
  return NULL;
}

int free_mpage(unsigned int page_addr) {
  unsigned int addr = page_addr;
  unsigned int p = addr / PAGE_SIZE;
  bitsmap[p / 32] &= ~(0b1 << (p % 32));
  return 0; // TODO : change returning value
}
