#include <pthread.h>
#include <stdio.h>

void* thread_func(void* arg) {
    int* result = malloc(sizeof(int));
    *result = 42;
    return result;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    int* retval;
    pthread_join(thread, (void**)&retval);
    
    printf("Основной поток: Получено число %d\n", *retval);
    free(retval); 
    return 0;
}