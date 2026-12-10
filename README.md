*This project has been created as part of the 42 curriculum by csimoes, <login2>.*

# push_swap

## Descrição

O `push_swap` recebe uma lista de inteiros (pilha **a**) e imprime na saída
padrão a sequência de operações (`sa sb ss pa pb ra rb rr rra rrb rrr`) que
ordena a pilha **a** em ordem crescente usando uma pilha auxiliar **b**.

O programa tem quatro estratégias:

| Flag          | Algoritmo                    | Classe (em nº de operações) |
|---------------|------------------------------|-----------------------------|
| `--simple`    | Selection sort               | O(n²)                       |
| `--medium`    | Chunks (faixas de índices)   | O(n√n)                      |
| `--complex`   | Radix sort LSD (base 2)      | O(n log n)                  |
| `--adaptive`  | Escolhe pela desordem        | depende da faixa (padrão)   |

`--bench` imprime no **stderr**, depois de ordenar: desordem, estratégia,
total de operações e a contagem de cada operação.

## Instruções

```bash
make
./push_swap 2 1 3 6 5 8
./push_swap --medium "4 67 3 87 23"
./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt | wc -l
```

- Sem argumentos: não imprime nada.
- Lista já ordenada: não imprime nenhuma operação.
- Erro (não-número, fora de `int`, duplicado): `Error\n` no stderr.

Regras do Makefile: `all`, `clean`, `fclean`, `re`.

## Algoritmos

Antes de ordenar, cada número recebe um **índice** (sua posição na lista
ordenada: 0 é o menor, n-1 o maior). Todos os algoritmos trabalham com esses
índices, o que deixa as contas simples (ex.: o radix só olha bits de 0..n-1).

### Desordem

Conta os pares `(i, j)` com `i` antes de `j` e `a[i] > a[j]` ("erros") e divide
pelo total de pares `n(n-1)/2`. 0 = ordenada, 1 = ordem inversa. É calculada
antes de qualquer operação. No código ela fica em centésimos de porcento
(inteiro de 0 a 10000), para evitar `float` e imprimir fácil com 2 casas.

### Simples — selection sort, O(n²)

1. Enquanto **a** tiver mais de 3 elementos e não estiver ordenada: gira **a**
   pelo caminho mais curto até o menor ficar no topo e faz `pb`.
2. Ordena os 3 que sobram com no máximo 2 operações.
3. `pa` até **b** ficar vazia.

Complexidade: levar o menor ao topo custa no máximo n/2 rotações; isso é feito
até n vezes, mais n `pb` e n `pa` → no máximo n²/2 + 2n = **O(n²)** operações.
Memória: O(n) (os nós das duas pilhas).

Por que selection e não insertion: a ideia cabe numa frase ("sempre manda o
menor para b") e o "menor que falta" é sempre o índice igual ao tamanho de b,
então não precisa procurar o mínimo.

### Médio — chunks, O(n√n)

1. Largura do chunk `k = 1,5·√n`. Enquanto **a** não estiver vazia, olha o topo:
   - índice ≤ tamanho de b → `pb` + `rb` (vai para o fundo de b);
   - índice ≤ tamanho de b + k → `pb` (fica no topo de b);
   - senão → `ra`.
2. Agora **b** está "quase decrescente". O maior de **b** é sempre o índice
   `tamanho de b - 1`: gira **b** pelo caminho mais curto até ele e faz `pa`.

Complexidade: cada volta completa em **a** manda para **b** pelo menos k
elementos, então há no máximo n/k voltas de até n rotações → O(n²/k) = O(n√n).
Na fase 2, **b** está organizada por faixas de tamanho ~k, então o maior está a
O(√n) posições do topo ou do fundo → n·O(√n). Total **O(n√n)**. Memória: O(n).

### Complexo — radix sort LSD, O(n log n)

Para cada bit do índice (do menos significativo ao mais): passa por toda a
pilha **a**; bit 0 → `pb`, bit 1 → `ra`. Depois `pa` até esvaziar **b**.
Como cada passada é estável, depois do último bit a pilha está ordenada.

Complexidade: são ⌈log₂ n⌉ passadas, cada uma com n operações (`ra`/`pb`) e no
máximo n `pa` → no máximo 2n·log₂ n = **O(n log n)**. Memória: O(n).

### Adaptativo

| Desordem          | Estratégia usada | Classe     |
|-------------------|------------------|------------|
| d < 0,2           | Simples          | O(n²)      |
| 0,2 ≤ d < 0,5     | Médio            | O(n√n)     |
| d ≥ 0,5           | Complexo         | O(n log n) |

Justificativa dos limiares (0,2 e 0,5, os do subject):

- **d < 0,2**: a lista já está quase em ordem. O selection sort para assim que
  **a** fica ordenada e o menor costuma estar perto do topo, então gasta pouco
  (ex.: ~140 ops para 100 números com d ≈ 0). O pior caso continua O(n²).
- **0,2 ≤ d < 0,5**: bagunça média; os chunks aproveitam que os números ainda
  estão "na região certa" e custam O(n√n).
- **d ≥ 0,5**: lista bem bagunçada; o radix tem custo fixo (não depende da
  ordem inicial) e é O(n log n).
- **n ≤ 5**: usa sempre o simples, que gasta menos (no máximo 2 ops para 3
  números e 10 para 5).

### Resultados medidos (pior caso em 20 listas aleatórias)

| Estratégia | 100 números | 500 números |
|------------|-------------|-------------|
| simples    | 1548        | 32825       |
| médio      | 607         | 5092        |
| complexo   | 1084        | 6784        |

Listas aleatórias têm desordem ≈ 0,5, então o adaptativo usa o complexo nelas.

## Organização do código

| Arquivo          | Conteúdo                                         |
|------------------|--------------------------------------------------|
| `main.c`         | inicialização, escolha da estratégia             |
| `parse.c`        | leitura das flags e dos números                  |
| `validate.c`     | checagem de duplicados                           |
| `stack.c`        | lista circular, índices, `is_sorted`             |
| `ops.c`          | as 11 operações (só imprime se fez algo)         |
| `disorder.c`     | cálculo da desordem                              |
| `sort_utils.c`   | `bring_to_top` e ordenação de 2–3 elementos      |
| `sort_simple.c`  | selection sort                                   |
| `sort_medium.c`  | chunks                                           |
| `sort_complex.c` | radix                                            |
| `bench.c`        | saída do `--bench`                               |

## Contribuições

- **csimoes**: _a preencher_
- **&lt;login2&gt;**: _a preencher_

## Recursos

- Subject push_swap (42), versão 1.2.
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)

### Uso de IA

_A preencher: descrever em quais tarefas e partes do projeto a IA foi usada
(ex.: rascunho dos algoritmos de ordenação, do `--bench` e deste README) e como
o resultado foi revisado e testado._
