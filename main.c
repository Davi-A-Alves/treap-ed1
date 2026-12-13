#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "treap.h"

static void ajuda(void) {
    printf("Comandos: i chave [prioridade] | r chave | b chave | p | q\n");
}

int main(int argc, char* argv[]) {
    unsigned semente = (argc > 1) ? (unsigned) atoi(argv[1]) : (unsigned) time(NULL);
    srand(semente);

    Treap* tr = cria_Treap();
    if (tr == NULL) {
        printf("Erro: sem memoria\n");
        return 1;
    }

    printf("treap (semente %u)\n", semente);

    char linha[128];
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        char cmd;
        int chave, prioridade;
        int lidos = sscanf(linha, " %c %d %d", &cmd, &chave, &prioridade);
        if (lidos < 1)
            continue;
        linha[strcspn(linha, "\r\n")] = '\0';
        printf("> %s\n", linha);

        if (cmd == 'q') {
            imprime_Treap(tr);
            break;
        } else if (cmd == 'p') {
            imprime_Treap(tr);
            continue;
        } else if (cmd == 'i' && lidos >= 2) {
            int ok = (lidos == 3) ? insere_prioridade_Treap(tr, chave, prioridade)
                                  : insere_Treap(tr, chave);
            if (!ok)
                printf("  %d ja existe\n", chave);
        } else if (cmd == 'r' && lidos >= 2) {
            if (!remove_Treap(tr, chave))
                printf("  %d nao esta na arvore\n", chave);
        } else if (cmd == 'b' && lidos >= 2) {
            int prio;
            if (busca_Treap(tr, chave, &prio))
                printf("  achou %d (prio %d)\n", chave, prio);
            else
                printf("  nao achou %d\n", chave);
        } else {
            ajuda();
            continue;
        }
        printf(verifica_Treap(tr) ? "  ok\n" : "  ERRO: regras quebradas\n");
    }

    libera_Treap(tr);
    return 0;
}
