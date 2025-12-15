#include "minicrt.h"

typedef struct _heap_header
{
    enum {
        HEAP_BLOCK_FREE = 0xABABABAB, //magic number
        HEAP_BLOCK_USED = 0xCDCDCDCD,
    } type;

    unsigned size;
    struct _heap_header* next;
    struct _heap_header* prev;
} heap_header;

#define ADDR_ADD(a, o) (((char*)(a)) + o)
#define HEADER_SIZE (sizeof(heap_header)) 

static heap_header* list_head = NULL;

void free(void* ptr){
    heap_header* header = (heap_header*)ADDR_ADD(ptr, -HEADER_SIZE);
    if(header->type != HEAP_BLOCK_USED){
        return;
    }

    header->type = HEAP_BLOCK_FREE;
    if(header->prev != NULL && header->prev->type == HEAP_BLOCK_FREE){
        //merge previous
        header->prev->size += HEADER_SIZE + header->size;
        header->prev->next = header->next;
        if(header->next != NULL){
            header->next->prev = header->prev;
        }
        header = header->prev;
    }

    if(header->next != NULL && header->next->type == HEAP_BLOCK_FREE){
        //merge next
        header->size += header->next->size;
        header->next = header->next->next;
    }
}

void* malloc(size_t size){
    heap_header *header;
    if(size == 0){
        return NULL;
    }

    header = list_head;
    while(header != 0){
        if(header->type == HEAP_BLOCK_USED){
            header = header->next;
            continue;
        }

        if(header->size > size + HEADER_SIZE &&
            header->size <= size + HEADER_SIZE * 2){
                header->type = HEAP_BLOCK_USED;
        }
        if(header->size > size + HEADER_SIZE *2){
            //split
            heap_header* next = (heap_header*)ADDR_ADD(header, HEADER_SIZE + size);
            next->type = HEAP_BLOCK_FREE;
            next->size = header->size - (size - HEADER_SIZE);
            next->next = header->next;
            next->prev = header;

            header->type = HEAP_BLOCK_USED;
            header->size = size + HEADER_SIZE;
            header->next = next;
            return ADDR_ADD(header, HEADER_SIZE);
        }
        header = header->next;
    }
    return NULL;
}

#ifndef WIN32
//Linux brk system call
static void* brk(void* end_data_segment) {
    long ret = 0;
    // brk system call number 12
    asm("movq $12, %%rax \n\t"
        "movq %1, %%rdi \n\t"
        "syscall \n\t"
        "movq %%rax, %0 \n\t"
        : "=r"(ret)
        : "m"(end_data_segment));
    return (void*)ret;
}
#endif

#ifdef WIN32
#include <windows.h>
#endif

int mini_crt_heap_init(){
    void* base = NULL;
    heap_header *header = NULL;
    unsigned heap_size = 1024 * 1024 * 32;

#ifdef WIN32
    base = VirtualAlloc(0, heap_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if(base == NULL){
        return 0;
    }
#else
    base = (void*)brk(0);
    void * end = ADDR_ADD(base, heap_size);
    end = (void*)brk(end);
    if(end == (void*)-1){
        return 0;
    }
#endif

    header = (heap_header*)base;
    header->type = HEAP_BLOCK_FREE;
    header->size = heap_size;
    header->next = NULL;
    header->prev = NULL;

    list_head = header;
    return 1;
} 

