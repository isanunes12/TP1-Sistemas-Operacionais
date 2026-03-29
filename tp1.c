#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define CONTAGEM_MAX 100

//Estrutura para passar dados às threads
typedef struct {
    int id;
} thread_dado;

pthread_barrier_t barreira;
pthread_mutex_t mutex_vencedor;
int vencedor_definido = 0;
int id_vencedor = -1;

void* contar(void* arg) {
    thread_dado* data = (thread_dado*)arg;
    int i;

    pthread_barrier_wait(&barreira);

    for (i = 0; i < CONTAGEM_MAX; i++) {
        printf("Thread %d: %d\n", data->id, i);
    }

    //Define quem chegou primeiro
    pthread_mutex_lock(&mutex_vencedor);
    if (!vencedor_definido) {
        vencedor_definido = 1;
        id_vencedor = data->id;
    }
    pthread_mutex_unlock(&mutex_vencedor);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_dado dados[NUM_THREADS];

    //Inicializa barreira e mutex
    pthread_barrier_init(&barreira, NULL, NUM_THREADS);
    pthread_mutex_init(&mutex_vencedor, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        dados[i].id = i;
        if (pthread_create(&threads[i], NULL, contar, &dados[i])) {
            fprintf(stderr, "Erro ao criar thread %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nFIM DA CORRIDA\n");
    printf("A thread vencedora foi a: %d\n", id_vencedor);

    //Limpeza
    pthread_barrier_destroy(&barreira);
    pthread_mutex_destroy(&mutex_vencedor);

    return 0;
}