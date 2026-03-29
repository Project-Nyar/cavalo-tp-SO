#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N_THREADS 5
#define MAX 100

int vencedor = -1;

pthread_barrier_t barreira;
pthread_mutex_t lock;

void* corrida(void* arg) {
    int id = *(int*)arg;

    // 🔹 Espera todas as threads (largada)
    pthread_barrier_wait(&barreira);

    // 🔹 Corrida
    for (int i = 0; i < MAX; i++) {
        printf("Thread %d: %d\n", id, i);
        //usleep(1000);
    }

    // 🔹 Tenta ser a vencedora
    pthread_mutex_lock(&lock);
    if (vencedor == -1) {
        vencedor = id;
    }
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[N_THREADS];
    int ids[N_THREADS];

    pthread_mutex_init(&lock, NULL);
    pthread_barrier_init(&barreira, NULL, N_THREADS);

    // 🔹 Cria threads
    for (int i = 0; i < N_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, corrida, &ids[i]);
    }

    // 🔹 Espera terminar
    for (int i = 0; i < N_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // 🔹 Resultado final
    printf("\n🏁 Vencedor: Thread %d\n", vencedor);

    pthread_mutex_destroy(&lock);
    pthread_barrier_destroy(&barreira);

    return 0;
}