#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static long thread_count = 0;

void* thread_func(void* arg) {
    
    usleep(1000000000); 
    return NULL;
}

int main() {


    while (1) {
        pthread_t thread;
        int result = pthread_create(&thread, NULL, thread_func, NULL);
        
        if (result != 0) {
            fprintf(stderr, "Ошибка создания потока %ld: %s\n", 
                    thread_count, strerror(result));
            break;
        }
        
        thread_count++;
        
        if (thread_count % 1000 == 0) {
            printf("Создано потоков: %ld\n", thread_count);
        }
        
        usleep(100); // 0,1 мс между созданием потоков
    }

    printf("\nИтог: создано %ld потоков\n", thread_count);
    printf("Программа завершена (но потоки остаются в памяти!).\n");
    
    return 0;
}
//Resource temporarily unavailable-cat /proc/sys/kernel/threads-max
//ulimit -a  
//ulimit -u 