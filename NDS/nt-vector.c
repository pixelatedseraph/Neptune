/* ```ALL  RIGHTS RESERVED``` 
    AUTHOR : Mazeed A. Carter

*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<utils.h>
#include<stdbool.h>
#include<stddef.h>

//#include"../nt-alloc/memorypool.h"

#include"nt-vector.h"

typedef struct NT_Vector
{
    union 
    {
        Slice   data;      // THIS IS FOR PRIMITIVIES LIKE INT,CHAR,DOUBLE,Slice (When Desugared) decays to void*, so it is incompetent storing pointers by itself
        void**  ptrArray; // THIS STORES THE POINTERS TO ANY AND ALL KINDS OF CUSTOM TYPES (STRUCTS). 
    };
    Type    type; //4
    size_t  sizeOf; //8
    size_t length; //8
    size_t capacity; //8
}NT_Vector;

_Thread_local MemoryPool* vectorMemoryPool;

#define ConversionToStringFromEnumeraton(LiteralType)    \
    res = request_allocation(vectorMemoryPool,20);       \
    resBuff = #LiteralType;                               \
    resBuffLength = strlen(resBuff);                     \
    strncpy(res.pointer,resBuff,resBuffLength);          \
    to_generic_deref(res,char,resBuffLength)= '\0';

static inline char* enum_to_string(Type type){
    Slice res;
    char* resBuff;
    size_t resBuffLength;
    switch (type)
    {

    case Int:
        ConversionToStringFromEnumeraton(Integer)
        return res.pointer;

    case Double:
        ConversionToStringFromEnumeraton(Double)
        return res.pointer;

    case Char:
        ConversionToStringFromEnumeraton(Character)
        return res.pointer;

    default:
        printf("[ERROR] Invalid Type(Will be Fixed Soon\n");
        return nullptr;
    }
}
#define InitVectorFieldsPrimitives(vectorMemoryPool,vector, type_, _SizeOf) \
    do { \
        (vector)->type = (type_); \
        (vector)->sizeOf = (_SizeOf); \
        (vector)->length = 0; \
        (vector)->capacity = 16; \
        (vector)->data = request_allocation(vectorMemoryPool,(vector)->capacity * (vector)->sizeOf); \
    } while(0) \

#define InitVectorFieldsUserTypes(vectorMemoryPool,vector, type_, _SizeOf) \
    do { \
        (vector)->type = (type_); \
        (vector)->sizeOf = (_SizeOf); \
        (vector)->length = 0; \
        (vector)->capacity = 16; \
        void** heapSpace = request_raw_allocation(vectorMemoryPool,(vector)->capacity * sizeof(void*)); \
        (vector)->ptrArray = heapSpace; \
    } while(0) \

#define UnBox(vector) { \
    if (!vector) {  \
        printf("In %s at %s : %d ",__FILE__,__func__,__LINE__); \
        printf("Null Vector Encountered\n"); \
    }\
}\

#define uc unsigned char
#define constructorMacro to_generic_ptr(vector,NT_Vector) 


NT_Vector* new_vector(Type type){
    //NT_Vector* vector = malloc(sizeof(NT_Vector));
    
    Slice vector = request_allocation(vectorMemoryPool,sizeof(NT_Vector));
    switch (type)
    {
    case Int:
        InitVectorFieldsPrimitives(vectorMemoryPool,to_generic_ptr(vector,NT_Vector),type,4);
        return constructorMacro;
        
    case Double:
        InitVectorFieldsPrimitives(vectorMemoryPool,to_generic_ptr(vector,NT_Vector),type,8);
        return constructorMacro;
    
    case Char:
        InitVectorFieldsPrimitives(vectorMemoryPool,to_generic_ptr(vector,NT_Vector),type,1);
        return constructorMacro;
    
    case GenericPtr:
        InitVectorFieldsUserTypes(vectorMemoryPool,to_generic_ptr(vector,NT_Vector),type,sizeof(void*));
        return constructorMacro;

    default:
        return nullptr;
    }
}

int push_back(NT_Vector* vector,void* data) /* Returns -1 if failure */{
    if(!vector || !data) return -1;
    
    while (vector->length >= vector->capacity){
        size_t new_capacity = vector->capacity * 2;

        Slice new_data = request_allocation(vectorMemoryPool,new_capacity * vector->sizeOf);
        if(!new_data.pointer) return -1;

        if(vector->type == GenericPtr) 
            memcpy(new_data.pointer,vector->ptrArray,vector->length*vector->sizeOf);
        else
            memcpy(new_data.pointer,vector->data.pointer,vector->length * vector->sizeOf);

        vector->data = new_data;
        vector->capacity = new_capacity;
    }
    if(vector->type == GenericPtr)
        vector->ptrArray[vector->length] = data;
    else
        memcpy(((uc*)vector->data.pointer + vector->length* vector->sizeOf), data,vector->sizeOf);

    vector->length++;
    return 1;
} 


int push_back_list(NT_Vector* vector,void* list_start,int offset){
    
    if(!vector || !list_start) return -1;

    for(int i = 0; i < offset ; ++i){
        int res = push_back(vector,(uc*)list_start+i * vector->sizeOf);
        if(res == -1) return res;
    } 
    return 1;
}

int push_back_generic_list(NT_Vector* vector,void** genericList,int offset){

    if(!vector || !genericList) return -1;

    for(int i = 0; i < offset ; ++i){
        int res = push_back(vector,genericList[i]);
        if(res == -1) return res;
    } 
    return 1;
}

void print_vector(NT_Vector* vector){

    switch (vector->type)
    {
    case Int:
        printf("[ ");
        for(int i = 0 ; i < (int)vector->length ; ++i){
            printf("%d ",*(int*)(((uc*)vector->data.pointer)+i * vector->sizeOf));
        } 
        printf("]");
        printf("\n");

        break;
    
    case Double:
        printf("[ ");
        for(int i = 0 ; i < (int)vector->length ; ++i){
            printf("%.9f ",*(double*)(((uc*)vector->data.pointer)+i * vector->sizeOf));
        }
        printf("]");
        printf("\n");
        break;

    case Char:
        printf("[ ");
        for(int i = 0 ; i < (int)vector->length ; ++i){
            printf("%c",*(((uc*)vector->data.pointer)+i * vector->sizeOf));
        } 
        printf(" ]");
        printf("\n");

        break;
    case GenericPtr:
        fprintf(stderr,"This Function isnt capable of printing 'GenericPtr' vectors\n");
        break;

    default:
        fprintf(stderr,"ERRORNEOUS VECTOR PASSED\n");
        break;
    }
}

#define VectorList -67

#define for_each_in_vector(vector,idx) for (int idx = 0 ; idx < (int)vector->length ; ++idx)
#define for_each_in_list(list,idx) for (int idx = 0 ;  idx < (int)arr_len(list) ; ++idx)


bool compare_lists(NT_Vector* vector,void* list,int list_length){

    if(!vector || !list) return false;

    if(vector != nullptr  && list != nullptr && list_length == VectorList) { // Comparing Two Vectors 
        if(vector->length != ((NT_Vector*)list)->length || ( vector->type != ((NT_Vector*)list)->type )){
            return false;
        }
        char* literalType = enum_to_string(vector->type);        
        for_each_in_vector(vector,idx){
            if(strcmp("Integer",literalType) == 0) {
                if(to_int_deref(vector->data,idx) != to_int_deref(((NT_Vector*)list)->data,idx)){
                    return false;
                }
            }
            else if(strcmp("Double",literalType) == 0){
                if(to_double_deref(vector->data,idx) != to_double_deref(((NT_Vector*)list)->data,idx)){
                    return false;
                }                
            }
            else if(strcmp("Character",literalType) == 0){
                if(to_char_deref(vector->data,idx) != to_char_deref(((NT_Vector*)list)->data,idx)){
                    return false;
                }                
            }
            else return false;             
        }
        return true;    
    }

    /* Actual List */
    if((int)vector->length != list_length){
        return false;
    }
    
    char* literalType = enum_to_string(vector->type);
    for_each_in_vector(vector,idx){
            if(strcmp("Integer",literalType) == 0) {
                if(to_int_deref(vector->data,idx) != *(((int*)list)+idx)){
                    return false;
                }
            }
            else if(strcmp("Double",literalType) == 0){
                if(to_double_deref(vector->data,idx) != *(((double*)list)+idx)){
                    return false;
                }                
            }
            else if(strcmp("Character",literalType) == 0){
                if(to_char_deref(vector->data,idx) != *(((char*)list)+idx)){
                    return false;
                }                
            }
            else return false;             
        }
    return true;
}



/* Returns the total number of faults! */
int get_mismatched_elements_count(int* __restrict vec_data, 
                        int* __restrict array,
                        int n){ 
    int errors = 0;
    
    for(int i = 0 ; i < n ; ++i){
        errors += (vec_data[i] != array[i]);
    }                        
    return errors;
}

size_t vector_size(NT_Vector* vector){
    if(!vector) return 0;
    return vector->length;
}

/* typedef struct DebugInfo{
    char fileName[100];
    char functionName[100];
    int  lineNumber;
}DebugInfo;
 */
static void* _vector_get_at_index(NT_Vector* vector,size_t index, const char* fileName,const char* functionName, int lineNumber){ /* Static Member,Call the Public Macro */
    if(!vector) return nullptr;

    if(index >= vector->length) {
        fprintf(stderr,"[Error] Index Out Of Bounds in %s at %s:%d\n",fileName,functionName,lineNumber);
        delete_pool_instance(vectorMemoryPool);
        exit(EXIT_FAILURE);
    }
    if(vector->type == GenericPtr){
        return vector->ptrArray[index];
    }
    return (void*)((uc*)(vector->data.pointer)+index * vector->sizeOf);
}

#define vector_get_at_index(vector,index)  \
    _vector_get_at_index(vector,index,__FILE__,__func__,__LINE__);  \

void* vector_get_front(NT_Vector* vector){
    if(!vector) return nullptr;
    return vector_get_at_index(vector,0);
}

void* vector_get_back(NT_Vector* vector){
    if(!vector) return nullptr;
    return vector_get_at_index(vector,vector->length-1);
}

int vector_set_at_index(NT_Vector* vector,size_t index,void* value){
    if(!vector) return -1;

    if(index >= vector->length) {
        fprintf(stderr,"[Error] Index Out Of Bounds \n");
        delete_pool_instance(vectorMemoryPool);
        exit(EXIT_FAILURE);
    }
    switch (vector->type)
    {
    case Int:
        *(int*)((uc*)(vector->data.pointer)+index * vector->sizeOf) = *(int*)value;
        return 0;
        
    case Double:
        *(double*)((uc*)(vector->data.pointer)+index * vector->sizeOf) = *(double*)value;
        return 0;

    case Char:
        *((uc*)(vector->data.pointer)+index * vector->sizeOf) = *(uc*)value;
        return 0;

    case GenericPtr:
        vector->ptrArray[index] = value;

    default:
        return -1;
    }
}

void set_memory_pool_variable(MemoryPool* mp){
    vectorMemoryPool = mp;
}

/* typedef struct Test{
    int     int_data;
    double  double_data;
    char*   string_data;
}Test;

Test* new_test_struct(int id,double dt,const char* text){

    Slice test =  request_allocation(vectorMemoryPool,sizeof(Test));

    to_generic_ptr(test,Test)->int_data = id;
    to_generic_ptr(test,Test)->double_data = dt;

    size_t strLength = strlen(text);

    Slice str = request_allocation(vectorMemoryPool,strLength+1);

    to_generic_ptr(test,Test)->string_data = str.pointer; // copy heap memory alloc

    memcpy(to_generic_ptr(test,Test)->string_data,
        text,
        strLength);

    to_generic_ptr(test,Test)->string_data[strLength] = '\0';

    return test.pointer;
}
 */


/* 
int main(){
    MemoryPool* mp = init_pool_instance();
    set_memory_pool_variable(mp);

    int arr[] = {1,2,3,4,5,6,7,8,9};

    NT_Vector* vector = new_vector(Int);
    push_back_list(vector,arr,arr_len(arr));

    int val = *(int*)vector_get_at_index(vector,100);

    int x = 10;
    vector_set_at_index(vector,0,&x);
    print_vector(vector);

    printf("Value at Index %d is %d \n",8,val);

    delete_pool_instance(mp);
    return 0;
} */


/* int main(){
    MemoryPool* mp = init_pool_instance();
    set_memory_pool_variable(mp);

    NT_Vector* vector =  new_vector(GenericPtr);

    void* test[] = {new_test_struct(10,20.7382,"HELLO"), new_test_struct(435678349,1234567.8921,"Welcome TO VECTOR API IN C (NEPTUNE LIBARARy) "), new_test_struct(356737,812243545.23562,"dsfcgvsdhsjfdghksdjhfk7819RUUGHDSDJUEGYDSDJUG")};


    push_back_generic_list(vector,test,arr_len(test));

    for(int i = 0 ; i < 3 ; ++i){
        int x = ((Test*)(vector->ptrArray[i]))->int_data;
        double y = ((Test*)(vector->ptrArray[i]))->double_data;
        char* str = ((Test*)(vector->ptrArray[i]))->string_data;
        printf("%d %.4f %s\n",x,y,str);
    }

    delete_pool_instance(mp);
    return 0;
} */


/* int main(){

    MemoryPool* mp = init_pool_instance();
    set_memory_pool_variable(mp);

    NT_Vector* vector1 = new_vector(Int);
    NT_Vector* vector2 = new_vector(Int);

    NT_Vector* vector3 = new_vector(GenericPtr);

    Test* test[3]; // 3 pointers to Test
    test[0] = new_test_struct(10,20.783,"TEST USER");
    test[1] = new_test_struct(10,2445.37,"RANDOM TEXT");
    test[2] = new_test_struct(10,7303.398389,"UBSAN IS GOATED ASF");

    push_back_list(vector3,test); // push pointers to vector->data.pointer

    int arr_int[100] = {
        123456789, 234567890, 345678901, 456789012, 567890123, 678901234, 789012345, 890123456, 901234567, 1012345678,
        1123456789, 1223456789, 1323456789, 1423456789, 1523456789, 1623456789, 1723456789, 1823456789, 1923456789, 2023456789,
        2123456789, -2147483648, -2047483648, -1947483648, -1847483648, -1747483648, -1647483648, -1547483648, -1447483648, -1347483648,
        -1247483648, -1147483648, -1047483648, -947483648, -847483648, -747483648, -647483648, -547483648, -447483648, -347483648,
        -247483648, -147483648, -47483648, 0, 47483648, 147483648, 247483648, 347483648, 447483648, 547483648,
        647483648, 747483648, 847483648, 947483648, 1047483648, 1147483648, 1247483648, 1347483648, 1447483648, 1547483648,
        1647483648, 1747483648, 1847483648, 1947483648, 2047483648, 2147483647, -1, -2, -3, -4,
        -5, -6, -7, -8, -9, -10, 11, 22, 33, 44,
        55, 66, 77, 88, 99, 111, 222, 333, 444, 555,
        666, 777, 888, 999, 1000, 2000, 3000, 4000, 5000, 6000
    };


    push_back_list(vector1,arr_int,arr_len(arr_int));
    push_back_list(vector2,arr_int,arr_len(arr_int));

    int test1 = compare_lists(vector1,arr_int,arr_len(arr_int)); // 1
    int test2 = compare_lists(vector2,arr_int,arr_len(arr_int)); // 1 
    int test3 = compare_lists(vector1,vector2,VectorList);       // 1


    printf("%d %d %d \n",test1,test2,test3);
    print_vector(vector1);
    print_vector(vector2);

    delete_pool_instance(mp);
    return 0;
}
 */

//manual memory mgmt 

/* int main(){
    NT_Vector* vec[3];
    
    vec[0] = NewVector(Double);
    vec[1] = NewVector(Char);
    vec[2] = NewVector(Int);


    char* string =  "HELLO Welcome to neptune Library ,All rights reserved to Mazeed A. Carter";

    int arr_int[100] = {
        123456789, 234567890, 345678901, 456789012, 567890123, 678901234, 789012345, 890123456, 901234567, 1012345678,
        1123456789, 1223456789, 1323456789, 1423456789, 1523456789, 1623456789, 1723456789, 1823456789, 1923456789, 2023456789,
        2123456789, -2147483648, -2047483648, -1947483648, -1847483648, -1747483648, -1647483648, -1547483648, -1447483648, -1347483648,
        -1247483648, -1147483648, -1047483648, -947483648, -847483648, -747483648, -647483648, -547483648, -447483648, -347483648,
        -247483648, -147483648, -47483648, 0, 47483648, 147483648, 247483648, 347483648, 447483648, 547483648,
        647483648, 747483648, 847483648, 947483648, 1047483648, 1147483648, 1247483648, 1347483648, 1447483648, 1547483648,
        1647483648, 1747483648, 1847483648, 1947483648, 2047483648, 2147483647, -1, -2, -3, -4,
        -5, -6, -7, -8, -9, -10, 11, 22, 33, 44,
        55, 66, 77, 88, 99, 111, 222, 333, 444, 555,
        666, 777, 888, 999, 1000, 2000, 3000, 4000, 5000, 6000
    };

    double arr[] = {
        1.23456789012345, 2.34567890123456, 3.45678901234567, 4.56789012345678, 5.67890123456789,
        6.78901234567890, 7.89012345678901, 8.90123456789012, 9.01234567890123, 10.12345678901234
    };

    push_back_list(vec[1],string,strlen(string));
    print_vector(vec[1]);
    printf("------------------------------------------------------------------------\n");

    push_back_list(vec[0],arr,arr_len(arr));
    print_vector(vec[0]); 
    printf("------------------------------------------------------------------------\n");

    push_back_list(vec[2],arr_int,arr_len(arr_int));
    print_vector(vec[2]);
    printf("------------------------------------------------------------------------\n");


    compare_all_elements(vec[2],arr_int,arr_len(arr_int));
    printf("\n");

    free_vector(vec[2]);
    free_vector(vec[1]);
    free_vector(vec[0]); 
} */