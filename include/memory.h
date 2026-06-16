#ifndef AOS_MEMORY_H
#define AOS_MEMORY_H

#include "types.h"

void memory_init(u32 total_bytes);
void *kmalloc(size_t size);
void kfree(void *ptr);
void *page_alloc(void);
void page_free(void *page);
void paging_init(void);
void paging_map(u32 vaddr, u32 paddr, u32 flags);
void paging_unmap(u32 vaddr);
u32 paging_get_phys(u32 vaddr);

#endif
