#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/tipos.h"
#include "../include/lista.h"
#include "../include/pilha.h"
#include "../include/fila.h"

typedef struct {
    char nomeDaPlaylist[TAMANHO_MAX];
    Musica *listagem;
} MinhaPlaylist;

Musica *biblioteca = NULL;
MinhaPlaylist playlist;
int playlistCriada = 0;

void limpaEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// -------- biblioteca --------

void cadastrarMusica() {
    char nomeMusica[TAMANHO_MAX], nomeArtista[TAMANHO_MAX];
    float duracao;

    printf("nome da musica: ");
    fgets(nomeMusica, TAMANHO_MAX, stdin);
    nomeMusica[strcspn(nomeMusica, "\n")] = '\0';

    printf("artista: ");
    fgets(nomeArtista, TAMANHO_MAX, stdin);
    nomeArtista[strcspn(nomeArtista, "\n")] = '\0';

    printf("duracao em minutos: ");
    scanf("%f", &duracao);
    limpaEntrada();

    biblioteca = adicionaNoFim(biblioteca, nomeMusica, nomeArtista, duracao);
    printf("musica cadastrada!\n");
}

void removerDaBiblioteca() {
    if (biblioteca == NULL) { printf("biblioteca vazia!\n"); return; }
    listaTodas(biblioteca);
    int posicao;
    printf("qual numero remover: ");
    scanf("%d", &posicao);
    limpaEntrada();
    biblioteca = removeMusica(biblioteca, posicao);
    printf("removida!\n");
}

void buscar() {
    char busca[TAMANHO_MAX];
    printf("nome ou artista: ");
    fgets(busca, TAMANHO_MAX, stdin);
    busca[strcspn(busca, "\n")] = '\0';
    buscaMusica(biblioteca, busca);
}

void menuBiblioteca() {
    int opcao;
    do {
        printf("\nbiblioteca\n");
        printf("1. cadastrar musica\n");
        printf("2. remover musica\n");
        printf("3. listar todas\n");
        printf("4. buscar\n");
        printf("0. voltar\n");
        printf("opcao: ");
        scanf("%d", &opcao);
        limpaEntrada();

        switch (opcao) {
            case 1: cadastrarMusica(); break;
            case 2: removerDaBiblioteca(); break;
            case 3: listaTodas(biblioteca); break;
            case 4: buscar(); break;
            case 0: break;
            default: printf("opcao invalida!\n");
        }
    } while (opcao != 0);
}

// -------- playlist --------

void criarPlaylist() {
    printf("nome da playlist: ");
    fgets(playlist.nomeDaPlaylist, TAMANHO_MAX, stdin);
    playlist.nomeDaPlaylist[strcspn(playlist.nomeDaPlaylist, "\n")] = '\0';
    playlist.listagem = NULL;
    playlistCriada = 1;
    printf("playlist \"%s\" criada!\n", playlist.nomeDaPlaylist);
}

void adicionarNaPlaylist() {
    if (!playlistCriada) { printf("cria uma playlist primeiro!\n"); return; }
    if (biblioteca == NULL) { printf("biblioteca vazia!\n"); return; }

    listaTodas(biblioteca);
    int posicao;
    printf("numero da musica: ");
    scanf("%d", &posicao);
    limpaEntrada();

    // busca a musica na posicao escolhida
    Musica *atual = biblioteca;
    int contador = 1;
    while (atual != NULL && contador < posicao) {
        atual = atual->proximo;
        contador++;
    }
    if (atual == NULL) { printf("posicao invalida!\n"); return; }

    playlist.listagem = adicionaNoFim(playlist.listagem, atual->nomeMusica, atual->nomeArtista, atual->duracao);
    printf("\"%s\" adicionada!\n", atual->nomeMusica);
}

void removerDaPlaylist() {
    if (!playlistCriada || playlist.listagem == NULL) { printf("playlist vazia!\n"); return; }
    listaTodas(playlist.listagem);
    int posicao;
    printf("numero pra remover: ");
    scanf("%d", &posicao);
    limpaEntrada();
    playlist.listagem = removeMusica(playlist.listagem, posicao);
    printf("removida!\n");
}

void verDetalhesPlaylist() {
    if (!playlistCriada) { printf("nenhuma playlist criada.\n"); return; }

    printf("\nplaylist: %s\n", playlist.nomeDaPlaylist);
    listaTodas(playlist.listagem);

    Musica *atual = playlist.listagem;
    int totalMusicas = 0;
    float tempoTotal = 0;
    while (atual != NULL) {
        totalMusicas++;
        tempoTotal += atual->duracao;
        atual = atual->proximo;
    }
    printf("total: %d musica(s) | %.1f min\n", totalMusicas, tempoTotal);
}

void playlistAutomatica() {
    // banco de musicas brasileiras para sortear
    char *musicas[][2] = {
        {"Evidencias",           "Chitaozinho e Xororo"},
        {"Ai Se Eu Te Pego",     "Michel Telo"},
        {"Voce e Linda",         "Caetano Veloso"},
        {"Como Nossos Pais",     "Elis Regina"},
        {"Aquarela",             "Toquinho"},
        {"Garota de Ipanema",    "Tom Jobim"},
        {"Pais e Filhos",        "Legiao Urbana"},
        {"Tempo Perdido",        "Legiao Urbana"},
        {"Eduardo e Monica",     "Legiao Urbana"},
        {"Admiravel Gado Novo",  "Ze Ramalho"},
        {"Faroeste Caboclo",     "Legiao Urbana"},
        {"Trem Bala",            "Ana Vilela"},
        {"Asa Branca",           "Luiz Gonzaga"},
        {"Baiao",                "Luiz Gonzaga"},
        {"O Vento",              "Chitaozinho e Xororo"}
    };
    float duracoes[] = {4.5, 3.2, 3.8, 4.1, 3.6, 3.0, 5.2, 4.8, 4.3, 4.7, 9.0, 4.0, 3.5, 2.9, 3.3};
    int total = 15;

    // limpa a playlist anterior se existir
    if (playlistCriada && playlist.listagem != NULL) {
        liberaLista(playlist.listagem);
        playlist.listagem = NULL;
    }

    strcpy(playlist.nomeDaPlaylist, "Brasileiro");
    playlistCriada = 1;

    srand((unsigned) time(NULL));

    // sorteia 3 indices diferentes
    int indices[3];
    int encontrados = 0;
    while (encontrados < 3) {
        int sorteado = rand() % total;
        int repetido = 0;
        for (int i = 0; i < encontrados; i++) {
            if (indices[i] == sorteado) { repetido = 1; break; }
        }
        if (!repetido) indices[encontrados++] = sorteado;
    }

    printf("\nplaylist \"Brasileiro\" montada com:\n");
    for (int i = 0; i < 3; i++) {
        playlist.listagem = adicionaNoFim(playlist.listagem, musicas[indices[i]][0], musicas[indices[i]][1], duracoes[indices[i]]);
        printf("  [%d] %s - %s\n", i + 1, musicas[indices[i]][0], musicas[indices[i]][1]);
    }
}

void menuPlaylist() {
    int opcao;
    do {
        printf("\nplaylist\n");
        printf("1. criar playlist\n");
        printf("2. adicionar musica\n");
        printf("3. remover musica\n");
        printf("4. ver detalhes\n");
        printf("5. montar playlist brasileira automatica\n");
        printf("0. voltar\n");
        printf("opcao: ");
        scanf("%d", &opcao);
        limpaEntrada();

        switch (opcao) {
            case 1: criarPlaylist(); break;
            case 2: adicionarNaPlaylist(); break;
            case 3: removerDaPlaylist(); break;
            case 4: verDetalhesPlaylist(); break;
            case 5: playlistAutomatica(); break;
            case 0: break;
            default: printf("opcao invalida!\n");
        }
    } while (opcao != 0);
}

// -------- reproducao --------

// embaralha a fila usando fisher-yates
ItemFila* embaralhaFila(ItemFila *inicio) {
    if (inicio == NULL) return NULL;

    int quantidade = 0;
    ItemFila *atual = inicio;
    while (atual != NULL) { quantidade++; atual = atual->proximo; }

    ItemFila **vetor = (ItemFila**) malloc(quantidade * sizeof(ItemFila*));
    atual = inicio;
    for (int i = 0; i < quantidade; i++) {
        vetor[i] = atual;
        atual = atual->proximo;
    }

    srand((unsigned) time(NULL));
    for (int i = quantidade - 1; i > 0; i--) {
        int sorteado = rand() % (i + 1);
        ItemFila *temp = vetor[i];
        vetor[i] = vetor[sorteado];
        vetor[sorteado] = temp;
    }

    // reconstroi os links do vetor embaralhado
    for (int i = 0; i < quantidade; i++) {
        vetor[i]->proximo = (i < quantidade - 1) ? vetor[i + 1] : NULL;
    }

    ItemFila *novoInicio = vetor[0];
    free(vetor);
    return novoInicio;
}

void reproduzir() {
    if (!playlistCriada || playlist.listagem == NULL) {
        printf("playlist vazia!\n");
        return;
    }

    // copia a playlist para a fila de reproducao
    ItemFila *filaRep = NULL;
    Musica *atual = playlist.listagem;
    while (atual != NULL) {
        filaRep = enqueue(filaRep, atual->nomeMusica, atual->nomeArtista, atual->duracao);
        atual = atual->proximo;
    }

    printf("modo: 1-normal  2-aleatorio\nopcao: ");
    int modo;
    scanf("%d", &modo);
    limpaEntrada();
    if (modo == 2) filaRep = embaralhaFila(filaRep);

    ItemHistorico *historico = NULL;

    char musicaAtual[TAMANHO_MAX], artistaAtual[TAMANHO_MAX];
    float duracaoAtual;
    int pausado = 0;

    filaRep = dequeue(filaRep, musicaAtual, artistaAtual, &duracaoAtual);

    int opcao;
    do {
        printf("\n==========================================\n");
        printf("  %s\n", pausado ? "[ PAUSADO ]" : "[ TOCANDO ]");
        printf("  %s - %s | %.1f min\n", musicaAtual, artistaAtual, duracaoAtual);
        printf("==========================================\n");
        printf("1-anterior  2-pausar/retomar  3-proxima\n");
        printf("4-add na fila  5-ver fila  6-historico\n");
        printf("0-sair\nopcao: ");
        scanf("%d", &opcao);
        limpaEntrada();

        switch (opcao) {

            case 1: // voltar para musica anterior
                if (isEmpty(historico)) {
                    printf("sem musica anterior!\n");
                } else {
                    // usa peek para mostrar qual musica vai voltar
                    char peekNome[TAMANHO_MAX], peekArtista[TAMANHO_MAX];
                    float peekDuracao;
                    peek(historico, peekNome, peekArtista, &peekDuracao);
                    printf("voltando para: %s\n", peekNome);

                    // devolve a atual para o inicio da fila
                    ItemFila *filaTemp = NULL;
                    filaTemp = enqueue(filaTemp, musicaAtual, artistaAtual, duracaoAtual);
                    char auxNome[TAMANHO_MAX], auxArtista[TAMANHO_MAX];
                    float auxDuracao;
                    while (!isEmptyFila(filaRep)) {
                        filaRep = dequeue(filaRep, auxNome, auxArtista, &auxDuracao);
                        filaTemp = enqueue(filaTemp, auxNome, auxArtista, auxDuracao);
                    }
                    filaRep = filaTemp;
                    historico = pop(historico, musicaAtual, artistaAtual, &duracaoAtual);
                    pausado = 0;
                }
                break;

            case 2: // pausar ou retomar
                pausado = !pausado;
                printf(pausado ? "pausado.\n" : "retomando...\n");
                break;

            case 3: // avancar para proxima
                if (isEmptyFila(filaRep)) {
                    printf("fim da playlist!\n");
                } else {
                    // usa peek para mostrar qual musica vem antes de avancar
                    char peekNome[TAMANHO_MAX], peekArtista[TAMANHO_MAX];
                    float peekDuracao;
                    peekFila(filaRep, peekNome, peekArtista, &peekDuracao);
                    printf("proxima: %s\n", peekNome);

                    historico = push(historico, musicaAtual, artistaAtual, duracaoAtual);
                    filaRep = dequeue(filaRep, musicaAtual, artistaAtual, &duracaoAtual);
                    pausado = 0;
                }
                break;

            case 4: {
                if (biblioteca == NULL) { printf("biblioteca vazia!\n"); break; }
                listaTodas(biblioteca);
                int posicao;
                printf("numero da musica: ");
                scanf("%d", &posicao);
                limpaEntrada();
                Musica *encontrada = biblioteca;
                int cont = 1;
                while (encontrada != NULL && cont < posicao) {
                    encontrada = encontrada->proximo;
                    cont++;
                }
                if (encontrada == NULL) { printf("posicao invalida!\n"); break; }
                filaRep = enqueue(filaRep, encontrada->nomeMusica, encontrada->nomeArtista, encontrada->duracao);
                printf("\"%s\" adicionada na fila!\n", encontrada->nomeMusica);
                break;
            }

            case 5:
                mostraFila(filaRep);
                break;

            case 6:
                mostraHistorico(historico);
                break;

            case 0:
                printf("saindo da reproducao...\n");
                break;

            default:
                printf("opcao invalida!\n");
        }

    } while (opcao != 0);

    liberaFila(filaRep);
    liberaHistorico(historico);
}

// -------- menu principal --------

int main() {
    int opcao;

    printf("Music Player\n");

    do {
        printf("\nmenu principal\n");
        printf("1. biblioteca\n");
        printf("2. playlist\n");
        printf("3. reproduzir\n");
        printf("0. sair\n");
        printf("opcao: ");
        scanf("%d", &opcao);
        limpaEntrada();

        switch (opcao) {
            case 1: menuBiblioteca(); break;
            case 2: menuPlaylist(); break;
            case 3: reproduzir(); break;
            case 0:
                liberaLista(biblioteca);
                if (playlistCriada) liberaLista(playlist.listagem);
                printf("ate mais!\n");
                break;
            default:
                printf("opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
