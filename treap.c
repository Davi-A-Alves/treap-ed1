#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "treap.h"

// Prioridades sorteadas entre 0 e 999. Poucos valores geram empates,
// e empates demais desbalanceiam a árvore.
#define PRIORIDADE_MAX 1000

typedef struct no {
    int chave;            // ordem da BST
    int prioridade;       // ordem da heap: pai > filhos
    struct no *esq;
    struct no *dir;
} No;

struct treap {
    No *raiz;
    int qtd;
};

Treap* cria_Treap(void) {
    Treap* tr = (Treap*) malloc(sizeof(Treap));
    if (tr == NULL)
        return NULL;
    tr->raiz = NULL;
    tr->qtd = 0;
    return tr;
}

static void libera_No(No* no) {
    if (no == NULL)
        return;
    libera_No(no->esq);
    libera_No(no->dir);
    free(no);
}

void libera_Treap(Treap* tr) {
    if (tr == NULL)
        return;
    libera_No(tr->raiz);
    free(tr);
}

static No* cria_No(int chave, int prioridade) {
    No* no = (No*) malloc(sizeof(No));
    if (no == NULL)
        return NULL;
    no->chave = chave;
    no->prioridade = prioridade;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

// Rotação à direita: o filho esquerdo f sobe e o pai p desce para a direita.
// Antes: p(f(A, B), C)    Depois: f(A, p(B, C))
// A subárvore B, entre f e p, passa de filho direito de f a filho esquerdo de p.
static No* rotacao_direita(No* p) {
    No* f = p->esq;
    printf("  rotacao a direita: %d sobe, %d desce\n", f->chave, p->chave);
    p->esq = f->dir;   // subárvore B troca de pai
    f->dir = p;
    return f;          // nova raiz da subárvore
}

// Rotação à esquerda: o filho direito sobe e o pai desce para a esquerda.
static No* rotacao_esquerda(No* p) {
    No* f = p->dir;
    printf("  rotacao a esquerda: %d sobe, %d desce\n", f->chave, p->chave);
    p->dir = f->esq;
    f->esq = p;
    return f;
}

// Insere como numa BST; na volta da recursão, sobe o nó novo
// com rotações enquanto a prioridade dele for maior que a do pai.
// *ok: 1 inseriu, 0 chave repetida, -1 falta de memória.
static No* insere_No(No* raiz, int chave, int prioridade, int* ok) {
    if (raiz == NULL) {
        No* novo = cria_No(chave, prioridade);
        *ok = (novo != NULL) ? 1 : -1;
        return novo;
    }
    if (chave < raiz->chave) {
        raiz->esq = insere_No(raiz->esq, chave, prioridade, ok);
        if (raiz->esq != NULL && raiz->esq->prioridade > raiz->prioridade)
            raiz = rotacao_direita(raiz);
    } else if (chave > raiz->chave) {
        raiz->dir = insere_No(raiz->dir, chave, prioridade, ok);
        if (raiz->dir != NULL && raiz->dir->prioridade > raiz->prioridade)
            raiz = rotacao_esquerda(raiz);
    } else {
        *ok = 0;   // chave repetida: a treap não guarda duplicatas
    }
    return raiz;
}

int insere_prioridade_Treap(Treap* tr, int chave, int prioridade) {
    if (tr == NULL)
        return 0;
    int ok = 0;
    tr->raiz = insere_No(tr->raiz, chave, prioridade, &ok);
    if (ok == 1)
        tr->qtd++;
    return ok == 1;
}

int insere_Treap(Treap* tr, int chave) {
    return insere_prioridade_Treap(tr, chave, rand() % PRIORIDADE_MAX);
}

// Acha o nó e o desce com rotações até ele ter no máximo um filho;
// sobe sempre o filho de maior prioridade, para a heap continuar válida.
static No* remove_No(No* raiz, int chave, int* ok) {
    if (raiz == NULL)
        return NULL;   // chave não encontrada
    if (chave < raiz->chave) {
        raiz->esq = remove_No(raiz->esq, chave, ok);
    } else if (chave > raiz->chave) {
        raiz->dir = remove_No(raiz->dir, chave, ok);
    } else if (raiz->esq == NULL || raiz->dir == NULL) {
        No* filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
        free(raiz);
        *ok = 1;
        return filho;  // o único filho (ou NULL) ocupa o lugar
    } else if (raiz->esq->prioridade > raiz->dir->prioridade) {
        raiz = rotacao_direita(raiz);
        raiz->dir = remove_No(raiz->dir, chave, ok);
    } else {
        raiz = rotacao_esquerda(raiz);
        raiz->esq = remove_No(raiz->esq, chave, ok);
    }
    return raiz;
}

int remove_Treap(Treap* tr, int chave) {
    if (tr == NULL)
        return 0;
    int ok = 0;
    tr->raiz = remove_No(tr->raiz, chave, &ok);
    if (ok)
        tr->qtd--;
    return ok;
}

// Busca de BST: a prioridade não participa.
int busca_Treap(Treap* tr, int chave, int* prioridade) {
    if (tr == NULL)
        return 0;
    No* atual = tr->raiz;
    while (atual != NULL) {
        if (chave == atual->chave) {
            if (prioridade != NULL)
                *prioridade = atual->prioridade;
            return 1;
        }
        atual = (chave < atual->chave) ? atual->esq : atual->dir;
    }
    return 0;
}

int tamanho_Treap(Treap* tr) {
    return (tr == NULL) ? 0 : tr->qtd;
}

static int altura_No(No* no) {
    if (no == NULL)
        return 0;
    int he = altura_No(no->esq);
    int hd = altura_No(no->dir);
    return 1 + (he > hd ? he : hd);
}

int altura_Treap(Treap* tr) {
    return (tr == NULL) ? 0 : altura_No(tr->raiz);
}

// Confere as duas regras: chave dentro do intervalo (min, max)
// herdado dos ancestrais e prioridade menor ou igual à do pai.
static int verifica_No(No* no, long long min, long long max, int prio_pai) {
    if (no == NULL)
        return 1;
    if (no->chave <= min || no->chave >= max)
        return 0;
    if (no->prioridade > prio_pai)
        return 0;
    return verifica_No(no->esq, min, no->chave, no->prioridade) &&
           verifica_No(no->dir, no->chave, max, no->prioridade);
}

int verifica_Treap(Treap* tr) {
    if (tr == NULL)
        return 0;
    return verifica_No(tr->raiz, (long long) INT_MIN - 1, (long long) INT_MAX + 1, INT_MAX);
}

// Árvore deitada: a raiz fica na coluna da esquerda,
// o filho direito aparece acima e o esquerdo abaixo.
static void imprime_No(No* no, int nivel) {
    if (no == NULL)
        return;
    imprime_No(no->dir, nivel + 1);
    for (int i = 0; i < nivel; i++)
        printf("          ");
    printf("(%d, %d)\n", no->chave, no->prioridade);
    imprime_No(no->esq, nivel + 1);
}

void imprime_Treap(Treap* tr) {
    if (tr == NULL || tr->raiz == NULL) {
        printf("  (arvore vazia)\n");
        return;
    }
    imprime_No(tr->raiz, 0);
    printf("  nos: %d | altura: %d | regras BST e heap: %s\n",
           tr->qtd, altura_Treap(tr), verifica_Treap(tr) ? "ok" : "QUEBRADAS");
}
