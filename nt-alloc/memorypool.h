#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

typedef __uint64_t u64;

typedef struct MemoryPool MemoryPool;

typedef struct Slice{
    void* pointer;
    u64   length; //including the byte in the pointer field above 
}Slice;


#define MB (1024 * 1024)

#define panic()  \
    fprintf(stderr,"Compile Time Services Couldnt be Initalized, Exiting...\n"); \
    exit(EXIT_FAILURE); \

#define to_int_deref(allocation,idx) *(((int*)allocation.pointer)+idx)
#define to_float_deref(allocation,idx) *(((float*)allocation.pointer)+idx)
#define to_double_deref(allocation,idx) *(((double*)allocation.pointer)+idx)
#define to_char_deref(allocation,idx) *(((char*)allocation.pointer)+idx)

#define to_generic_deref(allocation,type,idx) *(((type*)allocation.pointer)+idx)
#define to_generic_ptr(allocation,type) ((type*)allocation.pointer)

#define get_raw_pointer(allocation,idx) ((char*)(allocation.pointer))

MemoryPool* init_pool_instance();
void delete_pool_instance(MemoryPool* memoryPool);
Slice request_allocation(MemoryPool* memoryPool,u64 requestSize);
void* request_raw_allocation(MemoryPool* memoryPool,u64 requestSize);
void set_memory_pool_variable(MemoryPool* mp);


#endif