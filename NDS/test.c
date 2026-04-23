/* All rights reserved */

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"../nt-alloc/memorypool.h"
#include <assert.h>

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

#define to_int_deref_raw(pointer,idx) *(((int*)pointer)+idx)


typedef struct TestType{
    int     intvalue;
    float   floatvalue;
    char*   stringvalue;
}TestType;


typedef struct Test{
    void** array;
}Test;

/* Test* newTest(MemoryPool* mp){
    Slice test = request_allocation(mp,sizeof(Test));

    void** heapSpace = request_raw_allocation(mp,sizeof(void*) * 4);

    to_generic_ptr(test,Test)->alloc = heapSpace;

    return to_generic_ptr(test,Test);
} */


Test* newTest(){
    Test* test = malloc(sizeof(Test));

    void** heapSpace = malloc(sizeof(void*) * 3);

    test->array = heapSpace;

    return test;
}

void PrintDebugInformation(int* PtrA,int* PtrB,int* PtrC,void** array,Test* _array){
    printf("====================================================\n");
    printf("Variable Memory Addresses  \n");
    printf("  PtrA: %p\n  PtrB: %p\n  PtrC: %p\n",PtrA,PtrB,PtrC);
    printf("====================================================\n");
    printf("Stack Array Memory Addresses  \n");
    printf(" [0] %p\n [1] %p\n [2] %p\n",array[0],array[1],array[2]);
    printf("====================================================\n");
    printf("Heap Array Memory Addresses  \n");
    printf(" [0] %p\n [1] %p\n [2] %p\n",_array->array[0],_array->array[1],_array->array[2]);
    printf("====================================================\n");
    printf("Derefrenced Values From Variables   \n");
    printf("  *PtrA: %d\n  *PtrB: %d\n  *PtrC: %d\n",*PtrA,*PtrB,*PtrC);
    printf("====================================================\n");
    printf("Derefrenced Values From Stack Array   \n");
    printf(" [0] %d\n [1] %d\n [2] %d\n",*(int*)array[0],*(int*)array[1],*(int*)array[2]);
    printf("====================================================\n");
    printf("Derefrenced Values From Heap Array   \n");
    printf(" [0] %d\n [1] %d\n [2] %d\n",*(int*)_array->array[0],*(int*)_array->array[1],*(int*)_array->array[2]);

}

int main(){
    //MemoryPool* mp = init_pool_instance();

    Test* test = newTest();

    int x = 100;
    int y = 200;
    int z = 300 ;
    int *xa = &x;
    int *ya = &y;
    int *za = &z;

    void* sArray[] = {xa,ya,za};

    test->array[0] = xa;
    test->array[1] = ya;
    test->array[2] = za;

    PrintDebugInformation(xa,ya,za,sArray,test);



   /*  printf("%d \n",to_int_deref_raw(test->alloc[0],0));
    printf("%d \n",to_int_deref_raw(test->alloc[1],1));
    printf("%d \n",to_int_deref_raw(test->alloc[2],2));
    printf("%d \n",to_int_deref_raw(test->alloc[3],3));
  */

/*     for (int i = 0 ; i < 4 ; ++i){
        printf("%d \n",to_int_deref_raw(test->alloc[i],i));
    }
 */
    free(test->array);
    free(test);
    //delete_pool_instance(mp);
    return 0;
}

/* int main(){
    TestType t1 = {.intvalue =  100,.floatvalue = 3.1415};
    TestType t2 = {.intvalue =  200,.floatvalue = 6.2456};
    TestType t3 = {.intvalue =  300,.floatvalue = 785.7421};

    void* array[] = {&t1,&t2,&t3};

    printf("%d %d %d \n",((TestType*)array[0])->intvalue,((TestType*)array[1])->intvalue,((TestType*)array[2])->intvalue);
    printf("%.4f %.4f %.4f \n",((TestType*)array[0])->floatvalue,((TestType*)array[1])->floatvalue,((TestType*)array[2])->floatvalue);


    return 0;
} */



/* int main(){
    int x = 10;
    int y = 20;
    int z = 30;

    void* arr[] = {&x,&y,&z};

    void* firstVoidPointer = arr[0];
    void* secondVoidPointer = arr[1];
    void* thirdVoidPointer = arr[2];


    int firstVal = *(int*)firstVoidPointer; 
    int secondVal = *(int*)secondVoidPointer; 
    int thirdVal = *(int*)thirdVoidPointer; 

    printf("%d %d %d \n",*(int*)arr[0],*(int*)arr[1],*(int*)arr[2]);
    
   return 0;
} */