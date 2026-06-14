# Music Player

Trabalho de Estrutura de Dados — 3º Período

---

## O que o projeto faz

É um simulador de player de músicas que roda no terminal. Você cadastra músicas numa biblioteca, monta uma playlist com elas e aí pode reproduzir. Durante a reprodução dá pra avançar, voltar, pausar, adicionar músicas na fila na hora e ativar o modo aleatório (shuffle).

O histórico de músicas tocadas funciona de verdade — se você avançar três músicas e quiser voltar, ele vai voltando uma por uma na ordem certa.

---

## A parte mais difícil

A parte mais difícil foi separar o projeto em arquivos `.h` e `.c`. Eu nunca tinha feito isso antes e no começo não entendia o que ia em cada lugar — o que era só declaração, o que era implementação, como um arquivo enxergava o outro. Tive que usar IA pra entender essa parte, porque os exemplos que achei na internet eram muito simples e não ajudavam muito. Depois que entendi a lógica ficou mais fácil, mas foi o que mais travou o desenvolvimento.

---

## Como compilar e executar

**Usando o Makefile:**

```bash
make
./Music_Player
```

Ou compilando na mão:

```bash
gcc -Wall -I include -o Music_Player src/main.c src/lista.c src/pilha.c src/fila.c
./Music_Player
```

Para limpar o executável:

```bash
make clean
```

> Precisa ter o GCC instalado. Funciona no Linux e macOS. No Windows precisa do MinGW.
