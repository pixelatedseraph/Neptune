#ifndef NT_VECTOR_H
#define NT_VECTOR_H


#include"../nt-alloc/memorypool.h"

#define TypesList  \
    X(Int)         \
    X(Double)      \
    X(Char)        \
    X(GenericPtr)  \

#define X(Name) Name, 

typedef enum Type{
    TypesList
}Type;

#undef X

typedef struct NT_Vector NT_Vector;

NT_Vector* new_vector(Type type);

#define arr_len(array) (sizeof(array)/sizeof(array[0]))


int push_back(NT_Vector* vector,void* data);
int push_back_list(NT_Vector* vector,void* list_start,int offset);
int push_back_generic_list(NT_Vector* vector,void** genericList,int offset);

void print_vector(NT_Vector* vector);

size_t vector_size(NT_Vector* vector);
bool compare_lists(NT_Vector* vector,void* list,int list_length);
int get_mismatched_elements_count(int* __restrict vec_data, 
                        int* __restrict array,
                        int n);
#define vector_get_at_index(vector,index)  \
    _vector_get_at_index(vector,index,__FILE__,__func__,__LINE__);  \
                        
#endif