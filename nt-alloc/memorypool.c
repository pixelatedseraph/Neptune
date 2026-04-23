/* All rights reserved */

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"memorypool.h"

/* 128 Mb is SUfficient For every & all data structures */


typedef struct MemoryPool{
    void* dataStart;
    u64   totalMemory;
    u64   availableMemory;
    void* currentPointer;
    u64   offset; 
}MemoryPool;


MemoryPool* init_pool_instance(){
    MemoryPool* memoryPool = malloc(sizeof(MemoryPool));

    if(!memoryPool) {
        panic()
    }
        
    memoryPool->dataStart = memoryPool->currentPointer = malloc(128*(MB));

    if(!memoryPool->dataStart) {
        panic()
    }

    memoryPool->totalMemory = memoryPool->availableMemory = 128 * MB;
    memoryPool->offset = 0;

    return memoryPool;
} 

Slice request_allocation(MemoryPool* memoryPool,u64 requestSize){
    if(!memoryPool ||memoryPool->availableMemory <= requestSize ) {
        fprintf(stderr,"[Fatal Crash]\nHint : Pool Limit Exceeded(PLE), implement a dyanmic pool or create another pool instance\n");
        delete_pool_instance(memoryPool);
        panic()
    }

    Slice slice;
    slice.pointer = memoryPool->currentPointer;
    slice.length  = requestSize;

    memoryPool->currentPointer = (unsigned char*)memoryPool->currentPointer + slice.length;
    memoryPool->availableMemory -= requestSize;
    return slice;
}


void* request_raw_allocation(MemoryPool* memoryPool,u64 requestSize){
    if(!memoryPool ||memoryPool->availableMemory <= requestSize ) {
        fprintf(stderr,"[Fatal Crash]\nHint : Pool Limit Exceeded(PLE), implement a dyanmic pool or create another pool instance\n");
        delete_pool_instance(memoryPool);
        panic()
    }

    Slice slice;
    slice.pointer = memoryPool->currentPointer;
    slice.length  = requestSize;

    memoryPool->currentPointer = (unsigned char*)memoryPool->currentPointer + slice.length;
    memoryPool->availableMemory -= requestSize;
    return slice.pointer;
}

void delete_pool_instance(MemoryPool* memoryPool){
    if(!memoryPool) {
        panic()
    }
    free(memoryPool->dataStart);
    free(memoryPool);
}

/* int main(){
    MemoryPool* mp = init_pool_instance();
    //int* arr = request_allocation(mp,40);
    

    Slice DoubleArray = request_allocation(mp,sizeof(double) * 1000);
    for(int i = 0 ; i < 1000 ; ++i ){
        to_generic_deref(DoubleArray,double,i) =  3.1415;
        printf("%.4f ",to_generic_deref(DoubleArray,double,i));
    }

    printf("Task 1 finish \n");

    Slice arr = request_allocation(mp,sizeof(int) * 1000);
    
    for(int i = 0 ; i < 1000 ; ++i ){
        to_int_deref(arr,i) = (i + 1) * 10;
        //printf("%d ",to_int_deref(arr,i));
    }


    printf("Task 2 Finish\n");

    delete_pool_instance(mp);
    return 0;
} */


/* 
    #ifdef POOL_ABORT_ON_FAIL
    abort();
#else
    return NULL;
#endif
*/