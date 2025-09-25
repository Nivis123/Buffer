#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* thread_func(void* arg) {
    printf("Поток %lu: Запущен и завершен\n", pthread_self());
    return NULL;
}

int main() {
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED); // Устанавливаем в detached состояние

    while (1) {
        pthread_t thread;
        pthread_create(&thread, &attr, thread_func, NULL); 
        usleep(100000);
    }

    pthread_attr_destroy(&attr);
    return 0;
}