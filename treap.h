#ifndef TREAP_H
#define TREAP_H

typedef struct treap Treap;  // tipo opaco

Treap* cria_Treap(void);
void   libera_Treap(Treap* tr);

int    insere_Treap(Treap* tr, int chave);
int    insere_prioridade_Treap(Treap* tr, int chave, int prioridade);
int    remove_Treap(Treap* tr, int chave);
int    busca_Treap(Treap* tr, int chave, int* prioridade);

int    tamanho_Treap(Treap* tr);
int    altura_Treap(Treap* tr);
int    verifica_Treap(Treap* tr);
void   imprime_Treap(Treap* tr);

#endif
