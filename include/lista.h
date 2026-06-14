#ifndef LISTA_H
#define LISTA_H

#include "tipos.h"

Musica* criaMusica(char nomeMusica[], char nomeArtista[], float duracao);
Musica* adicionaNoFim(Musica *inicio, char nomeMusica[], char nomeArtista[], float duracao);
Musica* removeMusica(Musica *inicio, int posicao);
void listaTodas(Musica *inicio);
void buscaMusica(Musica *inicio, char busca[]);
void liberaLista(Musica *inicio);

#endif
