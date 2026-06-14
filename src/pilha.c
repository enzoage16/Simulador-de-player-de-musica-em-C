#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/pilha.h"

// push: insere a musica no topo da pilha
ItemHistorico* push(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float duracao) {
    ItemHistorico *novo = (ItemHistorico*) malloc(sizeof(ItemHistorico));
    if (novo == NULL) {
        printf("erro ao alocar memoria\n");
        return topo;
    }
    strcpy(novo->nomeMusica, nomeMusica);
    strcpy(novo->nomeArtista, nomeArtista);
    novo->duracao = duracao;
    novo->emCima = topo;
    return novo;
}

// pop: remove do topo e salva os dados da musica removida
ItemHistorico* pop(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float *duracao) {
    if (topo == NULL) return NULL;

    strcpy(nomeMusica, topo->nomeMusica);
    strcpy(nomeArtista, topo->nomeArtista);
    *duracao = topo->duracao;

    ItemHistorico *aux = topo;
    topo = topo->emCima;
    free(aux);
    return topo;
}

// peek: consulta o topo sem remover
void peek(ItemHistorico *topo, char nomeMusica[], char nomeArtista[], float *duracao) {
    if (topo == NULL) {
        printf("historico vazio.\n");
        return;
    }
    strcpy(nomeMusica, topo->nomeMusica);
    strcpy(nomeArtista, topo->nomeArtista);
    *duracao = topo->duracao;
}

// isEmpty: retorna 1 se a pilha estiver vazia
int isEmpty(ItemHistorico *topo) {
    return topo == NULL;
}

void mostraHistorico(ItemHistorico *topo) {
    if (topo == NULL) {
        printf("historico vazio.\n");
        return;
    }

    // mostra o peek antes de listar tudo
    printf("\nproxima ao voltar: %s - %s\n", topo->nomeMusica, topo->nomeArtista);

    ItemHistorico *atual = topo;
    int numero = 1;
    printf("\n--- historico (mais recente primeiro) ---\n");
    while (atual != NULL) {
        printf("[%d] %s - %s\n", numero, atual->nomeMusica, atual->nomeArtista);
        atual = atual->emCima;
        numero++;
    }
    printf("-----------------------------------------\n");
}

void liberaHistorico(ItemHistorico *topo) {
    ItemHistorico *aux;
    while (topo != NULL) {
        aux = topo;
        topo = topo->emCima;
        free(aux);
    }
}
