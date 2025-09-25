#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* thread_func(void* arg) {
    pthread_detach(pthread_self()); 
    printf("Поток %lu: Запущен и завершен\n", pthread_self());
    return NULL;
}

int main() {
    while (1) {
        pthread_t thread;
        pthread_create(&thread, NULL, thread_func, NULL);
        usleep(100000);
    }
    return 0;
}
