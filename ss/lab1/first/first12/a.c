#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* thread_func(void* arg) {
    printf("Child thread: Working...\n");
    sleep(3);
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    printf("Main thread: Waiting...\n");
    pthread_join(thread, NULL); 
    
    printf("Main thread: Child thread finished.\n");
    return 0;
}