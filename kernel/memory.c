#include "memory.h"
#include "console.h"
#include "util.h"

#define PAGE_SIZE 4096
#define MAX_PAGES 4096
#define HEAP_SIZE (512 * 1024)

extern char __kernel_end;

static u8 page_bitmap[MAX_PAGES / 8];
static u32 total_pages;
static u8 heap[HEAP_SIZE];

typedef struct block {
    u32 size;
    u32 free;
    struct block *next;
} block_t;

static block_t *heap_head;
static u32 page_directory[1024] __attribute__((aligned(4096)));
static u32 first_page_table[1024] __attribute__((aligned(4096)));

static void bit_set(u32 i) { page_bitmap[i / 8] |= (1 << (i % 8)); }
static void bit_clear(u32 i) { page_bitmap[i / 8] &= ~(1 << (i % 8)); }
static int bit_get(u32 i) { return (page_bitmap[i / 8] >> (i % 8)) & 1; }

void memory_init(u32 total_bytes) {
    memset(page_bitmap, 0, sizeof(page_bitmap));
    total_pages = total_bytes / PAGE_SIZE;
    if (total_pages > MAX_PAGES) total_pages = MAX_PAGES;

    u32 used_until = ((u32)&__kernel_end + PAGE_SIZE - 1) / PAGE_SIZE;
    for (u32 i = 0; i < used_until && i < total_pages; i++) bit_set(i);
    for (u32 i = total_pages; i < MAX_PAGES; i++) bit_set(i);

    heap_head = (block_t *)heap;
    heap_head->size = HEAP_SIZE - sizeof(block_t);
    heap_head->free = 1;
    heap_head->next = NULL;

    console_write("mem: pages=");
    console_write_dec(total_pages);
    console_write(" heap=512KB\n");
}

void *page_alloc(void) {
    for (u32 i = 0; i < total_pages; i++) {
        if (!bit_get(i)) {
            bit_set(i);
            void *p = (void *)(i * PAGE_SIZE);
            memset(p, 0, PAGE_SIZE);
            return p;
        }
    }
    return NULL;
}

void page_free(void *page) {
    u32 i = (u32)page / PAGE_SIZE;
    if (i < total_pages) bit_clear(i);
}

void *kmalloc(size_t size) {
    if (!size) return NULL;
    size = (size + 7) & ~7;
    block_t *b = heap_head;
    while (b) {
        if (b->free && b->size >= size) {
            if (b->size > size + sizeof(block_t) + 8) {
                block_t *n = (block_t *)((u8 *)(b + 1) + size);
                n->size = b->size - size - sizeof(block_t);
                n->free = 1;
                n->next = b->next;
                b->next = n;
                b->size = size;
            }
            b->free = 0;
            return b + 1;
        }
        b = b->next;
    }
    return NULL;
}

void kfree(void *ptr) {
    if (!ptr) return;
    block_t *b = ((block_t *)ptr) - 1;
    b->free = 1;
    for (block_t *c = heap_head; c; c = c->next) {
        while (c->next && c->free && c->next->free) {
            c->size += sizeof(block_t) + c->next->size;
            c->next = c->next->next;
        }
    }
}

void paging_init(void) {
    for (int i = 0; i < 1024; i++) {
        page_directory[i] = 0x00000002;
        first_page_table[i] = (i * PAGE_SIZE) | 0x3;
    }
    page_directory[0] = ((u32)first_page_table) | 0x3;
    __asm__ volatile ("mov %0, %%cr3" : : "r"(page_directory));
    u32 cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000;
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0));
}

void paging_map(u32 vaddr, u32 paddr, u32 flags) {
    u32 pd = vaddr >> 22;
    u32 pt = (vaddr >> 12) & 0x3ff;
    u32 *table;
    if (!(page_directory[pd] & 1)) {
        table = page_alloc();
        page_directory[pd] = ((u32)table) | 0x3;
    } else {
        table = (u32 *)(page_directory[pd] & 0xfffff000);
    }
    table[pt] = (paddr & 0xfffff000) | (flags & 0xfff) | 1;
    __asm__ volatile ("invlpg (%0)" : : "r"(vaddr) : "memory");
}

void paging_unmap(u32 vaddr) {
    u32 pd = vaddr >> 22;
    u32 pt = (vaddr >> 12) & 0x3ff;
    if (!(page_directory[pd] & 1)) return;
    u32 *table = (u32 *)(page_directory[pd] & 0xfffff000);
    table[pt] = 0;
    __asm__ volatile ("invlpg (%0)" : : "r"(vaddr) : "memory");
}

u32 paging_get_phys(u32 vaddr) {
    u32 pd = vaddr >> 22;
    u32 pt = (vaddr >> 12) & 0x3ff;
    if (!(page_directory[pd] & 1)) return 0;
    u32 *table = (u32 *)(page_directory[pd] & 0xfffff000);
    if (!(table[pt] & 1)) return 0;
    return (table[pt] & 0xfffff000) | (vaddr & 0xfff);
}
