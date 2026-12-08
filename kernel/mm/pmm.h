typedef struct {
  // offsets
  unsigned int flags;       // 0
  unsigned int mem_lower;   // 4
  unsigned int mem_upper;   // 8
  unsigned int boot_device; // 12
  unsigned int cmdline;     // 16
  unsigned int mods_count;  // 20
  unsigned int mods_addr;   // 24
  unsigned char _syms[16];  // 28
  unsigned int mmap_length; // 44
  unsigned int mmap_addr;   // 48
} __attribute__((packed)) multiboot_info_t;

typedef struct {
  unsigned int size;
  unsigned long long addr;
  unsigned long long len;
  unsigned int type;
} __attribute__((packed)) mmap_entry_t;

void pmm_init(multiboot_info_t *mbi_);
void *find_free_mpage();
int free_mpage(unsigned int page_addr);
