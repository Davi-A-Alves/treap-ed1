# Treap (Estrutura de Dados I)

Projeto final de ED1, UFPB, prof. Daniel Faustino.

- Nome: Davi Araujo Alves
- Matrícula: 20250017890
- Algoritmo escolhido: 13 - Treap
- Vídeo: https://www.youtube.com/watch?v=c_Yh7-w8fJo

Uma treap é uma árvore binária de busca pela chave e, ao msm tempo, um heap de máx. pela prioridade. A implementação em C é um TAD: o tipo `Treap` é opaco em `treap.h` e a estrutura só aparece em `treap.c`.

## Como compilar

```
gcc -Wall -Wextra -std=c99 main.c treap.c -o treap
```

## Como executar

```
./treap [semente]
./treap 42 < exemplos/entrada1.txt
```

A semente é opcional. Sem ela, o programa usa a hora atual. Com semente fixa, os sorteios de prioridade se repetem sempre iguais (bom p/ testar). As prioridades sorteadas ficam entre 0 e 999.

## Formato da entrada

Um comando por linha, digitado no teclado ou lido de um arq. redirecionado com `<`.

| Comando | Efeito |
|---|---|
| `i chave [prioridade]` | insere a chave; sem prioridade, ela é sorteada |
| `r chave` | remove a chave |
| `b chave` | busca a chave e mostra a prioridade |
| `p` | imprime a árvore |
| `q` | encerra o programa |

Chaves repetidas são recusadas. Dps de cada inserção, remoção ou busca, o programa confere as regras e mostra ok. A árvore aparece com o comando `p` e no final.

## Como ler a saída

Cada comando lido aparece com `>` na frente. Quando um nó sobe por rotação, sai uma linha `rot dir` ou `rot esq`. O `ok` confirma que as regras da BST e da heap continuam valendo. A árvore aparece deitada no `p` e no final: a raiz fica na esquerda, o filho direito em cima e o esquerdo embaixo, no formato `(chave,prioridade)`.

## Exemplo

Arquivo `exemplos/entrada1.txt`:

```
i 5 80
i 3 90
i 8 40
i 4 70
i 9 95
i 1 60
i 6 85
b 4
r 3
b 3
q
```

Comando `./treap 42 < exemplos/entrada1.txt`, saída esperada:

```
treap (semente 42)
> i 5 80
  ok
> i 3 90
  rot dir: 3 sobe
  ok
> i 8 40
  ok
> i 4 70
  ok
> i 9 95
  rot esq: 9 sobe
  rot esq: 9 sobe
  rot esq: 9 sobe
  ok
> i 1 60
  ok
> i 6 85
  rot dir: 6 sobe
  rot esq: 6 sobe
  ok
> b 4
  achou 4 (prio 70)
  ok
> r 3
  rot esq: 6 sobe
  rot esq: 5 sobe
  rot esq: 4 sobe
  ok
> b 3
  nao achou 3
  ok
> q
(9,95)
        (8,40)
    (6,85)
        (5,80)
            (4,70)
                (1,60)
6 nos, altura 5
```

## Complexidade

- Busca, inserção e remoção: O(log n) esperado e O(n) no pior caso (bem improv.).
- Espaço: O(n).

## Origem do código

Não há código reaproveitado. O código é próprio. Os nomes seguem o padrão da disciplina: `cria_X`, `insere_X`, `remove_X`, `libera_X`, com `X` igual a `Treap`.
