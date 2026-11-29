#ifndef DEQUE_H
#define DEQUE_H

typedef struct No{
    int valor;
    struct No *prev;
    struct No *prox;
}No;

typedef struct {
    No *inicio;
    int tamanho;
} Deque;

void deque_iniciar(Deque *d);
int deque_inserir_inicio(Deque *d, int valor);
int deque_inserir_fim(Deque *d, int valor);
int deque_remover_inicio(Deque *d, int *valor);
int deque_remover_fim(Deque *d, int *valor);
void deque_imprimir(const Deque *d);
void deque_liberar(Deque *d);

#endif