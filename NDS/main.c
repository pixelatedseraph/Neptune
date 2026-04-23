#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "nt-vector.h"


int main(){
    MemoryPool* mp = init_pool_instance();
    set_memory_pool_variable(mp);

    NT_Vector* vec = new_vector(Char);

    char* buff = "Hello World Welcome To my Neptune Library For C23";

    push_back_list(vec,buff,strlen(buff));
    
    print_vector(vec);
    
    _compare_all_elements(vec,buff,strlen(buff));
    
    delete_pool_instance(mp);
    return 0;
}

