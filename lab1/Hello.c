#include <stdio.h>


void hello_from_static_lib(); 

int Global_data;

int main(void) {

    printf("Hello, world!\n");

    hello_from_static_lib(); 
    printf("%p \n",&Global_data);

    return 0;
}

//gcc Hello.c -o Hello -L. -lmystaticlib
