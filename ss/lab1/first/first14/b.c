#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* thread_func(void* arg) {
    int counter = 0;
    while(1) {
        counter++; //Вычислительные циклы не прерываются,но можно попробовать через pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    }
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    
    sleep(1);
    pthread_cancel(thread);
    
    int result = pthread_join(thread, NULL);
    printf("Thread %s canceled\n", result == 0 ? "was" : "was not");
    
    return 0;
}