*This project has been created as part of the 42 curriculum by csimoes, <login2>.*

# push_swap

## Description

`push_swap` takes a list of integers (stack **a**) and prints on the standard
output the sequence of operations (`sa sb ss pa pb ra rb rr rra rrb rrr`) that
sorts stack **a** in ascending order, using an auxiliary stack **b**.

The program has four strategies:

| Flag          | Algorithm                    | Class (in number of operations) |
|---------------|------------------------------|---------------------------------|
| `--simple`    | Selection sort               | O(n²)                           |
| `--medium`    | Chunks (ranges of indexes)   | O(n√n)                          |
| `--complex`   | LSD radix sort (base 2)      | O(n log n)                      |
| `--adaptive`  | Picks one by disorder        | depends on the regime (default) |

`--bench` prints to **stderr**, after sorting: the disorder, the strategy, the
total number of operations and the count of each operation.

## Instructions

```bash
make
./push_swap 2 1 3 6 5 8
./push_swap --medium "4 67 3 87 23"
./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt | wc -l
```

- No arguments: prints nothing.
- Already sorted list: prints no operation.
- Error (not a number, outside `int` range, duplicate): `Error\n` on stderr.

Makefile rules: `all`, `clean`, `fclean`, `re`.

## Algorithms

Before sorting, each number gets an **index**: its position in the sorted list
(0 is the smallest, n-1 the largest). Every algorithm works on these indexes,
which keeps the logic simple (e.g. radix only looks at the bits of 0..n-1).

### Disorder

Counts the pairs `(i, j)` where `i` comes before `j` and `a[i] > a[j]`
("mistakes") and divides by the total number of pairs `n(n-1)/2`.
0 = sorted, 1 = reversed. It is computed before any operation. The code keeps
the two integers (mistakes and pairs) and never uses `float`:

- the adaptive choice compares them exactly (`d < 0.2` ⇔ `5·mistakes < pairs`,
  `d < 0.5` ⇔ `2·mistakes < pairs`), so rounding never changes the strategy;
- `--bench` prints the percentage rounded to 2 decimals
  (`(mistakes·10000 + pairs/2) / pairs` hundredths of a percent).

### Simple: selection sort, O(n²)

1. While **a** has more than 3 elements and is not sorted: rotate **a** the
   shortest way until the smallest is on top, then `pb`.
2. Sort the remaining 3 with at most 2 operations.
3. `pa` until **b** is empty.

Complexity: bringing the smallest to the top costs at most n/2 rotations; this
is done up to n times, plus n `pb` and n `pa` → at most n²/2 + 2n = **O(n²)**
operations. Memory: O(n) (the nodes of both stacks).

Why selection instead of insertion: the idea fits in one sentence ("always send
the smallest to b"), and the smallest one left is always the index equal to the
size of b, so there is no need to search for the minimum.

### Medium: chunks, O(n√n)

1. Chunk width `k = 1.5·√n`. While **a** is not empty, look at its top:
   - index ≤ size of b → `pb` + `rb` (goes to the bottom of b);
   - index ≤ size of b + k → `pb` (stays on top of b);
   - otherwise → `ra`.
2. Now **b** is "almost decreasing". The largest in **b** is always the index
   `size of b - 1`: rotate **b** the shortest way to it and `pa`.

Complexity: each full turn over **a** sends at least k elements to **b**, so
there are at most n/k turns of up to n rotations → O(n²/k) = O(n√n).
In phase 2, **b** is organized in ranges of size ~k, so the largest is O(√n)
positions away from the top or the bottom → n·O(√n). Total **O(n√n)**.
Memory: O(n).

### Complex: LSD radix sort, O(n log n)

For each bit of the index (least significant first): go through all of stack
**a**; bit 0 → `pb`, bit 1 → `ra`. Then `pa` until **b** is empty.
Each pass is stable, so after the last bit the stack is sorted.

Complexity: there are ⌈log₂ n⌉ passes, each with n operations (`ra`/`pb`) and
at most n `pa` → at most 2n·log₂ n = **O(n log n)**. Memory: O(n).

### Adaptive

| Disorder          | Strategy used | Class      |
|-------------------|---------------|------------|
| d < 0.2           | Simple        | O(n²)      |
| 0.2 ≤ d < 0.5     | Medium        | O(n√n)     |
| d ≥ 0.5           | Complex       | O(n log n) |

Rationale for the thresholds (0.2 and 0.5, the ones from the subject):

- **d < 0.2**: the list is almost in order. Selection sort stops as soon as
  **a** is sorted, and the smallest is usually near the top, so it is cheap
  (e.g. ~140 ops for 100 numbers with d ≈ 0). The worst case is still O(n²).
- **0.2 ≤ d < 0.5**: medium mess; chunks take advantage of numbers still being
  "in the right region" and cost O(n√n).
- **d ≥ 0.5**: very messy list; radix has a fixed cost (it does not depend on
  the initial order) and is O(n log n).
- **n ≤ 5**: the strategy (and the class shown by `--bench`) is still chosen
  by disorder, but every strategy then runs the small sort (selection + 3-element
  sort): at most 2 ops for 3 numbers and 10 for 5. For such a tiny n every class
  is a constant, so this does not change any complexity bound.

### Measured results (worst case over 20 random lists)

| Strategy | 100 numbers | 500 numbers |
|----------|-------------|-------------|
| simple   | 1548        | 32825       |
| medium   | 607         | 5092        |
| complex  | 1084        | 6784        |

Random lists have disorder ≈ 0.5, so adaptive uses complex on them.

## Code organization

| File             | Content                                        |
|------------------|------------------------------------------------|
| `main.c`         | initialization, strategy choice                |
| `parse.c`        | reading flags and numbers                      |
| `validate.c`     | duplicate check                                |
| `stack.c`        | circular list, indexes, `is_sorted`            |
| `ops.c`          | the 11 operations (prints only if it did something) |
| `disorder.c`     | disorder computation                           |
| `sort_utils.c`   | `bring_to_top` and sorting 2–3 elements        |
| `sort_simple.c`  | selection sort                                 |
| `sort_medium.c`  | chunks                                         |
| `sort_complex.c` | radix                                          |
| `bench.c`        | `--bench` output                               |

## Contributions

- **csimoes**: _to fill in_
- **&lt;login2&gt;**: _to fill in_

## Resources

- push_swap subject (42), version 1.2.
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)

### AI usage

_To fill in: describe which tasks and which parts of the project AI was used
for (e.g. drafting the sorting algorithms, the `--bench` output and this
README) and how the result was reviewed and tested._
