#ifndef FILA_H
#define FILA_H

#include "tipos.h"

// enqueue: insere no final da fila
ItemFila* enqueue(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float duracao);

// dequeue: remove do inicio da fila
ItemFila* dequeue(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float *duracao);

// peek: espiar o proximo sem remover
void peekFila(ItemFila *inicio, char nomeMusica[], char nomeArtista[], float *duracao);

// isEmpty: verifica se a fila esta vazia
int isEmptyFila(ItemFila *inicio);

void mostraFila(ItemFila *inicio);
void liberaFila(ItemFila *inicio);

#endif
