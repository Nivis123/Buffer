#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
    char* symbol;
} test_struct;

void* thread_func(void* arg) {
    test_struct* data = (test_struct*)arg;
    printf("Поток %lu: Запущен\n", pthread_self());
    printf("Data of struct: %d, %s\n", data->data, data->symbol);
    free(data->symbol); 
    free(data);        
    return NULL;
}

int main(void) {
    pthread_t thread;
    pthread_attr_t attr;
    
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    
    test_struct* test_data = (test_struct*)malloc(sizeof(test_struct));
    test_data->data = 666;
    test_data->symbol = strdup("Hello"); 
    
    if (pthread_create(&thread, &attr, thread_func, test_data) != 0) {
        perror("pthread_create failed");
        free(test_data->symbol);
        free(test_data);
        return 1;
    }
    pthread_attr_destroy(&attr);
    sleep(1);
    return 0;
}
//Когда мы используем атрибуты то с самого начала уверены что поток создастся detach