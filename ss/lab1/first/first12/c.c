#include <pthread.h>
#include <stdio.h>
#include <string.h>

void* thread_func(void* arg) {
    char* msg = "hello world";//Т.к у потоков разные стеки,то надо сделать на куче
    return msg;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    char* retval;
    pthread_join(thread, (void**)&retval);
    
    printf("Основной поток: Получена строка: %s\n", retval);
    free(retval); 
    return 0;
}