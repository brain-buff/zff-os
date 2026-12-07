#include "pmm.h"
#define BITSMAP_SIZE (1024 * 256)

extern unsigned char kernel_end[];
static unsigned int *bitsmap = 0;

static multiboot_info_t *mbi;

void pmm_init(multiboot_info_t *mbi_) {
  mbi = mbi_;

  if (mbi->flags & 1 << 6) {
    mmap_entry_t *entry = (mmap_entry_t *)mbi->mmap_addr;
    unsigned int end = mbi->mmap_length + mbi->mmap_addr;

    bitsmap = (unsigned int *)kernel_end;
    unsigned int first_p = (unsigned int)bitsmap + BITSMAP_SIZE;
    while ((unsigned int)entry < end) {
      if (entry->type == 1 && entry->len >= BITSMAP_SIZE) {
        break;
      }
      entry = (mmap_entry_t *)((unsigned int)entry + entry->size +
                               sizeof(entry->size));
    }
  }
}

unsigned int ffm(unsigned int block_c) {}
