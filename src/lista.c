#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/lista.h"

Musica* criaMusica(char nomeMusica[], char nomeArtista[], float duracao) {
    Musica *nova = (Musica*) malloc(sizeof(Musica));
    if (nova == NULL) {
        printf("erro ao alocar memoria\n");
        return NULL;
    }
    strcpy(nova->nomeMusica, nomeMusica);
    strcpy(nova->nomeArtista, nomeArtista);
    nova->duracao = duracao;
    nova->proximo = NULL;
    nova->anterior = NULL;
    return nova;
}

Musica* adicionaNoFim(Musica *inicio, char nomeMusica[], char nomeArtista[], float duracao) {
    Musica *nova = criaMusica(nomeMusica, nomeArtista, duracao);
    if (nova == NULL) return inicio;
    if (inicio == NULL) return nova;

    // percorre ate o ultimo no
    Musica *atual = inicio;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = nova;
    nova->anterior = atual;
    return inicio;
}

Musica* removeMusica(Musica *inicio, int posicao) {
    if (inicio == NULL) {
        printf("lista vazia!\n");
        return NULL;
    }

    Musica *atual = inicio;
    int contador = 1;
    while (atual != NULL && contador < posicao) {
        atual = atual->proximo;
        contador++;
    }

    if (atual == NULL) {
        printf("posicao invalida!\n");
        return inicio;
    }

    if (atual->anterior != NULL) atual->anterior->proximo = atual->proximo;
    if (atual->proximo != NULL) atual->proximo->anterior = atual->anterior;
    if (atual == inicio) inicio = inicio->proximo;

    free(atual);
    return inicio;
}

void listaTodas(Musica *inicio) {
    if (inicio == NULL) {
        printf("nenhuma musica cadastrada.\n");
        return;
    }

    Musica *atual = inicio;
    int numero = 1;
    printf("\n--- musicas ---\n");
    while (atual != NULL) {
        printf("[%d] %s - %s (%.1f min)\n", numero, atual->nomeMusica, atual->nomeArtista, atual->duracao);
        atual = atual->proximo;
        numero++;
    }
    printf("---------------\n");
}

void buscaMusica(Musica *inicio, char busca[]) {
    if (inicio == NULL) {
        printf("biblioteca vazia!\n");
        return;
    }

    Musica *atual = inicio;
    int encontrou = 0;
    printf("\n--- resultados para \"%s\" ---\n", busca);
    while (atual != NULL) {
        if (strstr(atual->nomeMusica, busca) != NULL || strstr(atual->nomeArtista, busca) != NULL) {
            printf("-> %s - %s (%.1f min)\n", atual->nomeMusica, atual->nomeArtista, atual->duracao);
            encontrou = 1;
        }
        atual = atual->proximo;
    }
    if (!encontrou) printf("nenhum resultado encontrado.\n");
}

void liberaLista(Musica *inicio) {
    Musica *aux;
    while (inicio != NULL) {
        aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }
}
