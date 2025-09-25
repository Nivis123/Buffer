#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* thread_func(void* arg) {
    while(1) {
        printf("Thread is running...\n");
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    sleep(3); 
    
    pthread_cancel(thread); 
    pthread_join(thread, NULL); 
    
    printf("Thread canceled\n");
    return 0;
}