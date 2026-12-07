#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "treap.h"

// Comandos (um por linha, pelo teclado ou por arquivo):
//   i chave [prioridade]   insere; sem prioridade, ela é sorteada
//   r chave                remove
//   b chave                busca
//   p                      imprime a árvore
//   q                      sai
static void ajuda(void) {
    printf("Comandos: i chave [prioridade] | r chave | b chave | p | q\n");
}

int main(int argc, char* argv[]) {
    // Semente opcional: a mesma semente gera os mesmos sorteios.
    unsigned semente = (argc > 1) ? (unsigned) atoi(argv[1]) : (unsigned) time(NULL);
    srand(semente);

    Treap* tr = cria_Treap();
    if (tr == NULL) {
        printf("Erro: sem memoria\n");
        return 1;
    }

    printf("Treap (semente %u)\n", semente);
    ajuda();

    char linha[128];
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        char cmd;
        int chave, prioridade;
        int lidos = sscanf(linha, " %c %d %d", &cmd, &chave, &prioridade);
        if (lidos < 1)
            continue;   // linha vazia

        if (cmd == 'q') {
            break;
        } else if (cmd == 'p') {
            imprime_Treap(tr);
        } else if (cmd == 'i' && lidos >= 2) {
            if (lidos == 3)
                printf("> insere %d com prioridade %d\n", chave, prioridade);
            else
                printf("> insere %d (prioridade sorteada)\n", chave);
            int ok = (lidos == 3) ? insere_prioridade_Treap(tr, chave, prioridade)
                                  : insere_Treap(tr, chave);
            if (!ok)
                printf("  chave %d ja existe\n", chave);
            imprime_Treap(tr);
        } else if (cmd == 'r' && lidos >= 2) {
            printf("> remove %d\n", chave);
            if (!remove_Treap(tr, chave))
                printf("  chave %d nao encontrada\n", chave);
            imprime_Treap(tr);
        } else if (cmd == 'b' && lidos >= 2) {
            int prio;
            printf("> busca %d\n", chave);
            if (busca_Treap(tr, chave, &prio))
                printf("  encontrada, prioridade %d\n", prio);
            else
                printf("  nao encontrada\n");
            imprime_Treap(tr);
        } else {
            ajuda();
        }
        printf("\n");
    }

    libera_Treap(tr);
    return 0;
}
