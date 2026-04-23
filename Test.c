#include<stdio.h>
#include"Neptune.h"

int main(){
    MemoryPool* mp = init_pool_instance();
    set_memory_pool_variable(mp);

    NT_Vector* vector = new_vector(Int);

    int x[100] = {13300};

    push_back_list(vector,x,arr_len(x));
    print_vector(vector);
    delete_pool_instance(mp);
    return 0;
}