# Treap (Estrutura de Dados I)

Projeto final de Estrutura de Dados I, UFPB, professor Daniel Faustino.

- Nome: Davi Araujo
- Matrícula: PREENCHER
- Algoritmo escolhido: 13 - Treap
- Vídeo: PREENCHER

Uma treap é uma árvore binária de busca pela chave e, ao mesmo tempo, um heap de máximo pela prioridade. A implementação em C é um TAD: o tipo `Treap` é opaco em `treap.h` e a estrutura só aparece em `treap.c`.

## Como compilar

```
gcc -Wall -Wextra -std=c99 main.c treap.c -o treap
```

## Como executar

```
./treap [semente]
./treap 42 < exemplos/entrada1.txt
```

A semente é opcional. Sem ela, o programa usa a hora atual. Com semente fixa, os sorteios de prioridade se repetem sempre iguais. As prioridades sorteadas ficam entre 0 e 999.

## Formato da entrada

Um comando por linha, digitado no teclado ou lido de um arquivo redirecionado com `<`.

| Comando | Efeito |
|---|---|
| `i chave [prioridade]` | insere a chave; sem prioridade, ela é sorteada |
| `r chave` | remove a chave |
| `b chave` | busca a chave e mostra sua prioridade |
| `p` | imprime a árvore |
| `q` | encerra o programa |

Chaves repetidas são recusadas. Depois de cada inserção, remoção ou busca, o programa confere as regras e mostra ok. A árvore aparece com o comando `p` e no final.

## Como ler a saída

A árvore é impressa deitada. A raiz fica na coluna da esquerda. O filho direito aparece acima do pai e o filho esquerdo abaixo, cada um mais afastado para a direita. Cada nó é escrito como `(chave, prioridade)`. A linha final mostra o número de nós, a altura e a verificação das regras da BST e do heap. Linhas de rotação indicam qual nó sobe e qual desce.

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
Treap (semente 42)
Comandos: i chave [prioridade] | r chave | b chave | p | q
> insere 5 com prioridade 80
(5, 80)
  nos: 1 | altura: 1 | regras BST e heap: ok

> insere 3 com prioridade 90
  rotacao a direita: 3 sobe, 5 desce
          (5, 80)
(3, 90)
  nos: 2 | altura: 2 | regras BST e heap: ok

> insere 8 com prioridade 40
                    (8, 40)
          (5, 80)
(3, 90)
  nos: 3 | altura: 3 | regras BST e heap: ok

> insere 4 com prioridade 70
                    (8, 40)
          (5, 80)
                    (4, 70)
(3, 90)
  nos: 4 | altura: 3 | regras BST e heap: ok

> insere 9 com prioridade 95
  rotacao a esquerda: 9 sobe, 8 desce
  rotacao a esquerda: 9 sobe, 5 desce
  rotacao a esquerda: 9 sobe, 3 desce
(9, 95)
                              (8, 40)
                    (5, 80)
                              (4, 70)
          (3, 90)
  nos: 5 | altura: 4 | regras BST e heap: ok

> insere 1 com prioridade 60
(9, 95)
                              (8, 40)
                    (5, 80)
                              (4, 70)
          (3, 90)
                    (1, 60)
  nos: 6 | altura: 4 | regras BST e heap: ok

> insere 6 com prioridade 85
  rotacao a direita: 6 sobe, 8 desce
  rotacao a esquerda: 6 sobe, 5 desce
(9, 95)
                              (8, 40)
                    (6, 85)
                              (5, 80)
                                        (4, 70)
          (3, 90)
                    (1, 60)
  nos: 7 | altura: 5 | regras BST e heap: ok

> busca 4
  encontrada, prioridade 70
(9, 95)
                              (8, 40)
                    (6, 85)
                              (5, 80)
                                        (4, 70)
          (3, 90)
                    (1, 60)
  nos: 7 | altura: 5 | regras BST e heap: ok

> remove 3
  rotacao a esquerda: 6 sobe, 3 desce
  rotacao a esquerda: 5 sobe, 3 desce
  rotacao a esquerda: 4 sobe, 3 desce
(9, 95)
                    (8, 40)
          (6, 85)
                    (5, 80)
                              (4, 70)
                                        (1, 60)
  nos: 6 | altura: 5 | regras BST e heap: ok

> busca 3
  nao encontrada
(9, 95)
                    (8, 40)
          (6, 85)
                    (5, 80)
                              (4, 70)
                                        (1, 60)
  nos: 6 | altura: 5 | regras BST e heap: ok
```

## Complexidade

- Busca, inserção e remoção: O(log n) esperado e O(n) no pior caso.
- Espaço: O(n).

## Origem do código

Não há código reaproveitado. O código é próprio. A convenção de nomes segue a da disciplina: `cria_X`, `insere_X`, `remove_X`, `libera_X`, com `X` igual a `Treap`.
