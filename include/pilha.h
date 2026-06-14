#ifndef PILHA_H
#define PILHA_H

#include "tipos.h"

// push: insere no topo
ItemHistorico* push(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float duracao);

// pop: remove do topo e retorna os dados
ItemHistorico* pop(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float *duracao);

// peek: espiar o topo sem remover
void peek(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float *duracao);

// isEmpty: verifica se a pilha esta vazia
int isEmpty(ItemHistorico *topo);

void mostraHistorico(ItemHistorico *topo);
void liberaHistorico(ItemHistorico *topo);

#endif
