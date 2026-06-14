#ifndef TIPOS_H
#define TIPOS_H

#define TAMANHO_MAX 100

// estrutura de cada musica na lista duplamente encadeada
typedef struct Musica {
    char nomeMusica[TAMANHO_MAX];
    char nomeArtista[TAMANHO_MAX];
    float duracao;
    struct Musica *proximo;
    struct Musica *anterior;
} Musica;

// no do historico usando pilha
typedef struct ItemHistorico {
    char nomeMusica[TAMANHO_MAX];
    char nomeArtista[TAMANHO_MAX];
    float duracao;
    struct ItemHistorico *emCima;
} ItemHistorico;

// no da fila de reproducao
typedef struct ItemFila {
    char nomeMusica[TAMANHO_MAX];
    char nomeArtista[TAMANHO_MAX];
    float duracao;
    struct ItemFila *proximo;
} ItemFila;

#endif
