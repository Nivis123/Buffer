#define _POSIX_C_SOURCE 199309L 
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <signal.h>


void* thread1_func(void* arg) {
    sigset_t all_signals;
    sigfillset(&all_signals);
    pthread_sigmask(SIG_BLOCK, &all_signals, NULL);
    
    printf("Thread 1: Blocked all signals\n");
    while(1) {
        sleep(1);
    }
    return NULL;
}

void sigint_handler(int sig) {
    printf("Thread 2: Received SIGINT\n");
}

void* thread2_func(void* arg) {
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    
    printf("Thread 2: Waiting for SIGINT\n");
    while(1) {
        sleep(1);
    }
    return NULL;
}

void* thread3_func(void* arg) {
    sigset_t wait_set;
    int sig;
    
    sigemptyset(&wait_set);
    sigaddset(&wait_set, SIGQUIT);
    
    printf("Thread 3: Waiting for SIGQUIT via sigwait()\n");
    sigwait(&wait_set, &sig);
    printf("Thread 3: Received SIGQUIT\n");
    
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;
    
    sigset_t block_set;
    sigemptyset(&block_set);
    sigaddset(&block_set, SIGINT);
    sigaddset(&block_set, SIGQUIT);
    pthread_sigmask(SIG_BLOCK, &block_set, NULL);
    
    pthread_create(&t1, NULL, thread1_func, NULL);
    pthread_create(&t2, NULL, thread2_func, NULL);
    pthread_create(&t3, NULL, thread3_func, NULL);
    
    printf("Main thread: Send SIGINT (Ctrl+C) or SIGQUIT (Ctrl+\\)\n");
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    
    return 0;
}