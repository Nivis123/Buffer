#include<stdio.h>
#include<unistd.h>

int main(){
    printf("Hello world!\n");
    int tmp;
    while (1){
        tmp = tmp *2;
        printf("%d\n",tmp);
        sleep(1);
    }
    
    
}