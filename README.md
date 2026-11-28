<p align="right">
  <a href="#-ed2--avl-trees">🇺🇸 English</a> ·
  <a href="#-ed2--árvores-avl">🇧🇷 Português</a>
</p>

# 📘 ED2 — AVL Trees

Practice project for **Data Structures II** — a self-balancing AVL Tree in C++ built on an abstract `Tree<T>` interface (balance factor, the four rotations LL, RR, LR and RL, insertion and removal with rebalancing, traversals, tree drawing with balance factors, and an optional rotation log).

> Federal Institute of Education, Science and Technology of Triângulo Mineiro — Campus Patrocínio
> Course: Systems Analysis and Development Technology — 4th Term — Evening
> Curricular Unit: Data Structures II
> Professor: Júnio Moreira

---

## 📁 Project Structure

```
ed2-avl-tree-cpp/
├── cmake-build-debug/
├── include/
│   ├── AVLTree.h
│   ├── LinkedQueue.h
│   ├── Queue.h
│   └── Tree.h
├── src/
│   └── AVLTreeTest.cpp
├── .gitignore
├── CMakeLists.txt
├── main.cpp
├── README.md
├── External Libraries/
└── Scratches and Consoles/
```

The tree lives in `include/` and is **header-only** (templates). The test suite is in `src/AVLTreeTest.cpp` and follows the same pattern as the other projects: each test prints the `Expected` value next to the real one.

| File | Responsibility |
|---|---|
| `Tree.h` | Pure abstract interface `Tree<T>` and the `PrintStrategy` enum. Shared with the BST and any other tree. |
| `AVLTree.h` | `AVLTree<T>`: `struct Node` (item, left, right, **height**), balance helpers, the rotations, `rebalance`, recursive helpers and the public API. |
| `Queue.h` / `LinkedQueue.h` | Queue used by the breadth-first (level-order) traversal. |
| `AVLTreeTest.cpp` | Tests for insertion, the four rotations, balancing, removal, duplicates, `insertRandom`, `clear` and `std::string` items. |

> **About the `Node`:** compared with the BST, each node also stores its own `height` (in edges: `nullptr` = −1, leaf = 0). That is what allows the balance factor to be computed in O(1).

---

## 📝 Operations

`n` is the number of nodes. Thanks to the balancing, the height is always O(log n).

| Operation | Technique | Complexity |
|---|---|---|
| `insert` | BST insertion, then `rebalance` on every node of the way back; duplicates are ignored | O(log n) |
| `search` | Same as the BST, over a tree that is always balanced | O(log n) |
| `remove` | BST removal (successor with two children), then `rebalance` on the way back | O(log n) |
| `rotateRight` / `rotateLeft` | Relink three pointers and update two heights | O(1) |
| `rebalance` | Update the height, compute the balance factor and choose among LL, LR, RR and RL | O(1) |
| `print(IN_ORDER / PRE_ORDER / POST_ORDER)` | Depth-first recursion (DFS) | O(n) |
| `print(LEVEL_ORDER)` | Breadth-first (BFS) with a `LinkedQueue`, one level per line | O(n) |
| `print(DRAW)` | Recursive drawing, each item followed by its balance factor, like `20[0]` | O(n) |
| `size`, `isEmpty` | Counter updated on every `insert` and `remove` | O(1) |
| `height` | Read from the root, because each node stores its height | O(1) |
| `clear`, destructor | Post-order deletion | O(n) |

> **The balance factor:** `FB(x) = h(left) − h(right)`. A tree is AVL when `FB` is −1, 0 or +1 for **every** node. When an insertion or a removal produces `FB = ±2`, a rotation restores the property. The height of an AVL tree with `n` nodes never exceeds about `1.44 · log₂(n + 2)`.

### The four cases

| Case | Condition | Fix |
|---|---|---|
| **LL** (Left-Left) | `FB(x) = +2` and `FB(y) ≥ 0` | `rotateRight(x)` |
| **RR** (Right-Right) | `FB(x) = −2` and `FB(z) ≤ 0` | `rotateLeft(x)` |
| **LR** (Left-Right) | `FB(x) = +2` and `FB(y) < 0` | `x->left = rotateLeft(y)`, then `rotateRight(x)` |
| **RL** (Right-Left) | `FB(x) = −2` and `FB(z) > 0` | `x->right = rotateRight(z)`, then `rotateLeft(x)` |

Naming used in the code: `x` is the unbalanced node, `y` its left child, `z` its right child, and `A`, `B`, `C` are the subtrees in in-order order.

<details>
<summary><strong>Examples for each operation</strong></summary>

### 1. Insertion with a Rotation (LR)
```
insert: 9 0 1 5

after 9:    9[0]
after 0:    9[+1]
            └── 0[0]
after 1:    1[0]                 (Left-Right rotation on 9)
            ├── 0[0]
            └── 9[0]
after 5:    1[-1]
            ├── 0[0]
            └── 9[+1]
                └── 5[0]

size = 4, height = 2
```
Inserting 1 under 0 leaves 9 with `FB = +2` and its child 0 with `FB = −1`, which is the LR case.

### 2. The Four Rotations
```
Insertion order   Case   Log (setShowRotations(true))
30 20 10          LL     [LL] node 30 (BF=+2): single RIGHT rotation
10 20 30          RR     [RR] node 10 (BF=-2): single LEFT rotation
30 10 20          LR     [LR] node 30 (BF=+2, child BF=-1): double rotation (LEFT on 10, RIGHT on 30)
10 30 20          RL     [RL] node 10 (BF=-2, child BF=+1): double rotation (RIGHT on 30, LEFT on 10)

In all four cases the result is the same:  PRE_ORDER 20 10 30
```

### 3. Rotations in Sequence
```
insert: 10 20 30 5 3 25 27      (RR, LL and LR happen along the way)

20[0]
├── 5[0]
│   ├── 3[0]
│   └── 10[0]
└── 27[0]
    ├── 25[0]
    └── 30[0]

size = 7, height = 2
```

### 4. Traversals
```
insert: 30 20 40 10 25 35 50

IN_ORDER:    10 20 25 30 35 40 50      (sorted order)
PRE_ORDER:   30 20 10 25 40 35 50
POST_ORDER:  10 25 20 35 50 40 30
LEVEL_ORDER: 30
             20 40
             10 25 35 50
```

### 5. Sequential Insertions (the BST worst case)
```
insert 1 2 3 ... 15

BST:  height = 14   (a linked list)
AVL:  height = 3    (a perfect tree)

PRE_ORDER: 8 4 2 1 3 6 5 7 12 10 9 11 14 13 15
```

### 6. Removal
```
insert: 30 20 40 10 25 50

30[0]                          after remove(10)  (leaf)
├── 20[0]                      and remove(30)    (two children: successor 40)
│   ├── 10[0]
│   └── 25[0]                  40[+1]
└── 40[-1]                     ├── 20[-1]
    └── 50[0]                  │   └── 25[0]
                               └── 50[0]

size = 4
```

### 7. Removal that Triggers a Rotation
```
insert: 20 10 30 5        PRE_ORDER 20 10 5 30
remove(30)                the root becomes left-heavy (Left-Left case)
                          PRE_ORDER 10 5 20, height = 1
```

### 8. Search, Duplicates and Empty Tree
```
search(25)  ->  true          insert 10 three times  ->  size = 1
search(99)  ->  false         print(DRAW) on an empty tree  ->  Empty tree
```

</details>

---

## 💻 How to Run

Compile the test suite from the **root** of the repository:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o avl-test src/AVLTreeTest.cpp
./avl-test
```

---

## ⚠️ Design Notes

- **Interface first:** `AVLTree<T>` inherits from `Tree<T>`, the same interface as the BST, so code written against `Tree<T>` works with both.
- **Only `operator<` is required from `T`** (plus `operator<<` for printing). Equality is derived from it. Duplicates are ignored.
- **Heights are in edges:** `heightOf(nullptr) = −1` and a leaf has height 0. The `FB` formula depends on this convention.
- **`updateHeight` order matters:** in a rotation, the node that went **down** (`x`) must be updated first, and then the node that went **up** (`y` or `z`), because the second height depends on the first.
- **Every recursive helper returns the root of the subtree** (`node->left = insertNode(node->left, ...)` and `return rebalance(node)`). A rotation can change the root of the subtree, so the parent must relink whatever comes back.
- **Double rotations relink the child first:** `x->left = rotateLeft(y)` assigns the result, because the first rotation changes who is `x`'s child.
- **`FB(y) = 0` happens only after a removal** (never after an insertion) and it needs a **single** rotation. That is why the test is `FB(y) >= 0` for LL and `FB(z) <= 0` for RR.
- **Removal with two children:** copy the successor's item, then remove the successor from the right subtree. The `ignored` flag keeps that inner removal from changing the counter twice.
- **`setShowRotations(true)`** prints each rotation (didactic use). It belongs to `AVLTree` only and is not part of the `Tree` contract.
- **`insertRandom` is numeric only:** for other types it throws `std::logic_error`.
- **Copying is disabled** (`= delete`): a shallow copy would delete the same nodes twice.

---

## ✅ Requirements

- C++17 compiler or newer (GCC, Clang, or MSVC)
- CMake ≥ 3.20
- CLion (recommended) or any IDE/editor of your choice

---

## 📚 Reference

Class material: *AVL Trees* (Data Structures II, Professor Júnio Moreira).

<br>

<p align="right">
  <a href="#-ed2--avl-trees">🇺🇸 English</a> ·
  <a href="#-ed2--árvores-avl">🇧🇷 Português</a>
</p>

<br>

<details>
<summary><strong>🇧🇷 Clique para ver a versão em Português</strong></summary>

# 📘 ED2 — Árvores AVL

Projeto de fixação para **Estrutura de Dados II** — uma Árvore AVL autobalanceada em C++ construída sobre a interface abstrata `Tree<T>` (fator de balanceamento, as quatro rotações LL, RR, LR e RL, inserção e remoção com rebalanceamento, percursos, desenho da árvore com os fatores de balanceamento e um registro opcional das rotações).

> Instituto Federal de Educação, Ciência e Tecnologia do Triângulo Mineiro — Campus Patrocínio
> Curso: Tecnologia em Análise e Desenvolvimento de Sistemas — 4º Período — Noturno
> Unidade Curricular: Estrutura de Dados II
> Professor: Júnio Moreira

---

## 📁 Estrutura do Projeto

```
ed2-avl-tree-cpp/
├── cmake-build-debug/
├── include/
│   ├── AVLTree.h
│   ├── LinkedQueue.h
│   ├── Queue.h
│   └── Tree.h
├── src/
│   └── AVLTreeTest.cpp
├── .gitignore
├── CMakeLists.txt
├── main.cpp
├── README.md
├── External Libraries/
└── Scratches and Consoles/
```

A árvore fica em `include/` e é **apenas de cabeçalhos** (templates). A suíte de testes está em `src/AVLTreeTest.cpp` e segue o mesmo padrão dos outros projetos: cada teste imprime o valor `Expected` ao lado do valor real.

| Arquivo | Responsabilidade |
|---|---|
| `Tree.h` | Interface abstrata pura `Tree<T>` e o enum `PrintStrategy`. Compartilhada com a ABB e qualquer outra árvore. |
| `AVLTree.h` | `AVLTree<T>`: `struct Node` (item, left, right, **height**), auxiliares de balanceamento, as rotações, `rebalance`, auxiliares recursivos e a API pública. |
| `Queue.h` / `LinkedQueue.h` | Fila usada no percurso em largura (por níveis). |
| `AVLTreeTest.cpp` | Testes de inserção, das quatro rotações, balanceamento, remoção, duplicatas, `insertRandom`, `clear` e itens `std::string`. |

> **Sobre o `Node`:** em comparação com a ABB, cada nó guarda também a sua própria `height` (em arestas: `nullptr` = −1, folha = 0). É isso que permite calcular o fator de balanceamento em O(1).

---

## 📝 Operações

`n` é o número de nós. Graças ao balanceamento, a altura é sempre O(log n).

| Operação | Técnica | Complexidade |
|---|---|---|
| `insert` | Inserção de ABB e depois `rebalance` em cada nó do caminho de volta; duplicatas são ignoradas | O(log n) |
| `search` | Igual à ABB, sobre uma árvore sempre balanceada | O(log n) |
| `remove` | Remoção de ABB (sucessor com dois filhos) e depois `rebalance` no caminho de volta | O(log n) |
| `rotateRight` / `rotateLeft` | Religar três ponteiros e atualizar duas alturas | O(1) |
| `rebalance` | Atualizar a altura, calcular o fator de balanceamento e escolher entre LL, LR, RR e RL | O(1) |
| `print(IN_ORDER / PRE_ORDER / POST_ORDER)` | Recursão em profundidade (DFS) | O(n) |
| `print(LEVEL_ORDER)` | Largura (BFS) com uma `LinkedQueue`, um nível por linha | O(n) |
| `print(DRAW)` | Desenho recursivo, cada item seguido do seu fator de balanceamento, como `20[0]` | O(n) |
| `size`, `isEmpty` | Contador atualizado em todo `insert` e `remove` | O(1) |
| `height` | Lida da raiz, pois cada nó guarda a sua altura | O(1) |
| `clear`, destrutor | Remoção em pós-ordem | O(n) |

> **O fator de balanceamento:** `FB(x) = h(esq) − h(dir)`. Uma árvore é AVL quando o `FB` vale −1, 0 ou +1 em **todos** os nós. Quando uma inserção ou remoção produz `FB = ±2`, uma rotação restaura a propriedade. A altura de uma AVL com `n` nós nunca passa de aproximadamente `1,44 · log₂(n + 2)`.

### Os quatro casos

| Caso | Condição | Correção |
|---|---|---|
| **LL** (Esquerda-Esquerda) | `FB(x) = +2` e `FB(y) ≥ 0` | `rotateRight(x)` |
| **RR** (Direita-Direita) | `FB(x) = −2` e `FB(z) ≤ 0` | `rotateLeft(x)` |
| **LR** (Esquerda-Direita) | `FB(x) = +2` e `FB(y) < 0` | `x->left = rotateLeft(y)` e depois `rotateRight(x)` |
| **RL** (Direita-Esquerda) | `FB(x) = −2` e `FB(z) > 0` | `x->right = rotateRight(z)` e depois `rotateLeft(x)` |

Nomes usados no código: `x` é o nó desbalanceado, `y` o seu filho esquerdo, `z` o seu filho direito, e `A`, `B`, `C` são as subárvores em ordem em-ordem.

<details>
<summary><strong>Exemplos de cada operação</strong></summary>

### 1. Inserção com Rotação (LR)
```
insert: 9 0 1 5

após 9:     9[0]
após 0:     9[+1]
            └── 0[0]
após 1:     1[0]                 (rotação Esquerda-Direita em 9)
            ├── 0[0]
            └── 9[0]
após 5:     1[-1]
            ├── 0[0]
            └── 9[+1]
                └── 5[0]

size = 4, height = 2
```
Inserir 1 abaixo de 0 deixa o 9 com `FB = +2` e o seu filho 0 com `FB = −1`, que é o caso LR.

### 2. As Quatro Rotações
```
Ordem de inserção   Caso   Registro (setShowRotations(true))
30 20 10            LL     [LL] node 30 (BF=+2): single RIGHT rotation
10 20 30            RR     [RR] node 10 (BF=-2): single LEFT rotation
30 10 20            LR     [LR] node 30 (BF=+2, child BF=-1): double rotation (LEFT on 10, RIGHT on 30)
10 30 20            RL     [RL] node 10 (BF=-2, child BF=+1): double rotation (RIGHT on 30, LEFT on 10)

Nos quatro casos o resultado é o mesmo:  PRE_ORDER 20 10 30
```

### 3. Rotações em Sequência
```
insert: 10 20 30 5 3 25 27      (RR, LL e LR acontecem pelo caminho)

20[0]
├── 5[0]
│   ├── 3[0]
│   └── 10[0]
└── 27[0]
    ├── 25[0]
    └── 30[0]

size = 7, height = 2
```

### 4. Percursos
```
insert: 30 20 40 10 25 35 50

IN_ORDER:    10 20 25 30 35 40 50      (ordem crescente)
PRE_ORDER:   30 20 10 25 40 35 50
POST_ORDER:  10 25 20 35 50 40 30
LEVEL_ORDER: 30
             20 40
             10 25 35 50
```

### 5. Inserções Sequenciais (o pior caso da ABB)
```
insert 1 2 3 ... 15

ABB:  height = 14   (uma lista encadeada)
AVL:  height = 3    (uma árvore perfeita)

PRE_ORDER: 8 4 2 1 3 6 5 7 12 10 9 11 14 13 15
```

### 6. Remoção
```
insert: 30 20 40 10 25 50

30[0]                          após remove(10)  (folha)
├── 20[0]                      e remove(30)     (dois filhos: sucessor 40)
│   ├── 10[0]
│   └── 25[0]                  40[+1]
└── 40[-1]                     ├── 20[-1]
    └── 50[0]                  │   └── 25[0]
                               └── 50[0]

size = 4
```

### 7. Remoção que Dispara uma Rotação
```
insert: 20 10 30 5        PRE_ORDER 20 10 5 30
remove(30)                a raiz fica pesada à esquerda (caso Esquerda-Esquerda)
                          PRE_ORDER 10 5 20, height = 1
```

### 8. Busca, Duplicatas e Árvore Vazia
```
search(25)  ->  true          insert 10 três vezes  ->  size = 1
search(99)  ->  false         print(DRAW) em árvore vazia  ->  Empty tree
```

</details>

---

## 💻 Como Executar

Compile a suíte de testes a partir da **raiz** do repositório:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o avl-test src/AVLTreeTest.cpp
./avl-test
```

---

## ⚠️ Notas de Projeto

- **Interface primeiro:** `AVLTree<T>` herda de `Tree<T>`, a mesma interface da ABB, então o código escrito contra `Tree<T>` funciona com as duas.
- **Só o `operator<` é exigido de `T`** (mais o `operator<<` para imprimir). A igualdade é derivada dele. Duplicatas são ignoradas.
- **As alturas são em arestas:** `heightOf(nullptr) = −1` e uma folha tem altura 0. A fórmula do `FB` depende dessa convenção.
- **A ordem do `updateHeight` importa:** em uma rotação, o nó que **desceu** (`x`) deve ser atualizado primeiro e depois o que **subiu** (`y` ou `z`), porque a segunda altura depende da primeira.
- **Todo auxiliar recursivo devolve a raiz da subárvore** (`node->left = insertNode(node->left, ...)` e `return rebalance(node)`). Uma rotação pode trocar a raiz da subárvore, então o pai precisa religar o que voltar.
- **Rotações duplas religam o filho primeiro:** `x->left = rotateLeft(y)` atribui o resultado, porque a primeira rotação muda quem é o filho de `x`.
- **`FB(y) = 0` só acontece após uma remoção** (nunca após uma inserção) e exige rotação **simples**. Por isso o teste é `FB(y) >= 0` para LL e `FB(z) <= 0` para RR.
- **Remoção com dois filhos:** copie o item do sucessor e depois remova o sucessor da subárvore direita. A flag `ignored` impede que essa remoção interna altere o contador duas vezes.
- **`setShowRotations(true)`** imprime cada rotação (uso didático). Ele pertence só à `AVLTree` e não faz parte do contrato `Tree`.
- **`insertRandom` é só numérico:** para outros tipos ele lança `std::logic_error`.
- **A cópia é desabilitada** (`= delete`): uma cópia rasa liberaria os mesmos nós duas vezes.

---

## ✅ Requisitos

- Compilador C++17 ou mais recente (GCC, Clang ou MSVC)
- CMake ≥ 3.20
- CLion (recomendado) ou qualquer IDE/editor de sua preferência

---

## 📚 Referência

Material de aula: *Árvores AVL* (Estrutura de Dados II, Professor Júnio Moreira).

</details>
