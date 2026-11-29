#include <stdio.h>
#include <stdlib.h>
#include "deque.h"


void deque_iniciar(Deque *d){
    d->inicio = NULL;
    d->tamanho = 0;
}

/*Bloco responsavel por criar o No e ligar a ultima posicao com a primeira*/
static No *ligar_no(Deque *d, int valor){
    No *novo = (No *)malloc(sizeof(No));
    if(!novo) return NULL;
    novo->valor = valor;

    if(d->inicio == NULL){
        novo->prev = novo;
        novo->prox = novo;
    }else{
        No *ultimo = d->inicio->prev;
        novo->prox = d->inicio;
        novo->prev = ultimo;
        ultimo->prox = novo;
        d->inicio->prev = novo;
    }
    d->tamanho++;
    return novo;
}

int deque_inserir_fim(Deque *d, int valor){
    No *novo = ligar_no(d, valor);
    if(!novo) return 0;
    if(d->inicio == NULL) d->inicio = novo;
    return 1;
}

int deque_inserir_inicio(Deque *d, int valor){
    No *novo = ligar_no(d, valor);
    if(!novo) return 0;
    d->inicio = novo;
    return 1;
}

int deque_remover_inicio(Deque *d, int *valor){
    if (d-> inicio == NULL) return 0;
    No *r = d->inicio;
    if(valor) *valor = r->valor;

    if(d->tamanho == 1){
        d->inicio = NULL;
    }else{
        r->prev->prox = r->prox;
        r->prox->prev = r->prev;
        d->inicio = r->prox;
    }
    free(r);
    d->tamanho--;
    return 1;
}

int deque_remover_fim(Deque *d, int *valor){
    if (d->inicio == NULL) return 0;
    No *r = d->inicio->prev;
    if(valor) *valor = r->valor;

    if(d->tamanho == 1){
        d->inicio = NULL;
    }else{
        r->prev->prox = d->inicio;
        d->inicio->prev = r->prev;
    }
    free(r);
    d->tamanho--;
    return 1;
}

void deque_imprimir(const Deque *d){
    printf("[");
    if (d->inicio){
        const No *p = d->inicio;
        do{
            printf("%d", p-> valor);
            p = p->prox;
        }while (p != d->inicio);
    }
}

void deque_liberar(Deque *d){
    while (d->inicio) deque_remover_inicio(d, NULL);
}