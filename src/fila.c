#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/fila.h"

// enqueue: insere no final da fila (FIFO)
ItemFila* enqueue(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float duracao) {
    ItemFila *novo = (ItemFila*) malloc(sizeof(ItemFila));
    if (novo == NULL) {
        printf("erro ao alocar memoria\n");
        return inicio;
    }
    strcpy(novo->nomeMusica, nomeMusica);
    strcpy(novo->nomeArtista, nomeArtista);
    novo->duracao = duracao;
    novo->proximo = NULL;

    if (inicio == NULL) return novo;

    ItemFila *atual = inicio;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;
    return inicio;
}

// dequeue: remove do inicio da fila e salva os dados
ItemFila* dequeue(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float *duracao) {
    if (inicio == NULL) return NULL;

    strcpy(nomeMusica, inicio->nomeMusica);
    strcpy(nomeArtista, inicio->nomeArtista);
    *duracao = inicio->duracao;

    ItemFila *aux = inicio;
    inicio = inicio->proximo;
    free(aux);
    return inicio;
}

// peekFila: consulta o proximo da fila sem remover
void peekFila(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float *duracao) {
    if (inicio == NULL) {
        printf("fila vazia.\n");
        return;
    }
    strcpy(nomeMusica, inicio->nomeMusica);
    strcpy(nomeArtista, inicio->nomeArtista);
    *duracao = inicio->duracao;
}

// isEmptyFila: retorna 1 se a fila estiver vazia
int isEmptyFila(ItemFila *inicio) {
    return inicio == NULL;
}

void mostraFila(ItemFila *inicio) {
    if (inicio == NULL) {
        printf("fila de reproducao vazia.\n");
        return;
    }

    // mostra o peek antes de listar tudo
    printf("\nproxima na fila: %s - %s\n", inicio->nomeMusica, inicio->nomeArtista);

    ItemFila *atual = inicio;
    int numero = 1;
    printf("\n--- proximas na fila ---\n");
    while (atual != NULL) {
        printf("[%d] %s - %s (%.1f min)\n", numero, atual->nomeMusica, atual->nomeArtista, atual->duracao);
        atual = atual->proximo;
        numero++;
    }
    printf("------------------------\n");
}

void liberaFila(ItemFila *inicio) {
    ItemFila *aux;
    while (inicio != NULL) {
        aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }
}
