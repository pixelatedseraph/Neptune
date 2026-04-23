#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<assert.h>

#include"../nt-alloc/memorypool.h"

typedef struct VoidArr{
    void** array;
}VoidArr;

typedef struct TestStruct{
    int number_data;
    double double_data;
    char* string_data;
}TestStruct;

VoidArr* newVoidArr(MemoryPool* mp){
    Slice newArr = request_allocation(mp,sizeof(VoidArr));
    
    void** heapSpace = request_raw_allocation(mp,sizeof(void*)*3);

    to_generic_ptr(newArr,VoidArr)->array = heapSpace;
    return newArr.pointer;
}

void PrintDebugInformation(int* PtrA,int* PtrB,int* PtrC,void** array,VoidArr* _array){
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



void UpdatedPrintDebugInformation(VoidArr* array,TestStruct* test){
    printf("====================================================\n");
    printf("Object Fields Memory Addresses  \n");
    printf("  number_data: %p\n  double_data: %p\n  string_data: %p\n",&test->number_data,&test->double_data,&test->string_data);
    printf("====================================================\n");
    printf("Heap Array Memory Addresses  \n");
    printf(" [0] %p\n [1] %p\n [2] %p\n ",_array->array[0],_array->array[1],_array->array[2]);
    printf("====================================================\n");
    printf("Derefrenced Values From Variables   \n");
    printf("  *PtrA: %d\n  *PtrB: %d\n  *PtrC: %d\n",*PtrA,*PtrB,*PtrC);
    printf("====================================================\n");
    printf("Derefrenced Values From Heap Array   \n");
    printf(" [0] %d\n [1] %d\n [2] %d\n",*(int*)_array->array[0],*(int*)_array->array[1],*(int*)_array->array[2]);

}

TestStruct* newTestStruct(MemoryPool* mp,int nd,double dd, char* sd){
    TestStruct* newTest = request_raw_allocation(mp,sizeof(TestStruct));

    newTest->number_data = 10;
    newTest->double_data = 3.14;
    size_t stringLength  = strlen(sd+1);
    newTest->string_data = request_raw_allocation(mp,stringLength);
    
    memcpy(newTest->string_data,sd,stringLength);
    return newTest;
}

void push_element(VoidArr* voidArr, TestStruct* testStruct,int idx){
    memcpy(voidArr->array[idx],testStruct,sizeof(TestStruct));
}

int main(){
    MemoryPool* mp = init_pool_instance();

/*     int VarA = 10;
    int VarB = 20;
    int VarC = 30;



    int* PtrA = &VarA;
    int* PtrB = &VarB;
    int* PtrC = &VarC;

    VoidArr* _array = newVoidArr(mp);
    _array->array[0] = PtrA;
    _array->array[1] = PtrB;
    _array->array[2] = PtrC;

    void* array[] = {PtrA,PtrB,PtrC};
 */


    VoidArr* arr =  newVoidArr(mp);
    TestStruct* ts = newTestStruct(mp,100,3.1345,"Hello");

    push_element(arr,ts,0);

    //PrintDebugInformation(PtrA,PtrB,PtrC,array,_array);

    delete_pool_instance(mp);
    return 0;
}