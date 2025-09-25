#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void cleanup_handler(void* arg) {
    printf("Cleaning up: %s\n", (char*)arg);
    free(arg);
}

void* thread_func(void* arg) {
    char* str = malloc(20);
    strcpy(str, "hello world");
    
    pthread_cleanup_push(cleanup_handler, str);
    
    while(1) {
        printf("%s\n", str);
        sleep(1);
        pthread_testcancel(); 
    }
    
    pthread_cleanup_pop(0); 
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    sleep(3);
    pthread_cancel(thread);
    pthread_join(thread, NULL);
    
    printf("Thread canceled and memory freed\n");
    return 0;
}