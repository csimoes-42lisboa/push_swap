*This project has been created as part of the 42 curriculum by csimoes, direzend.*

# push_swap

## Description

`push_swap` takes a list of integers (stack **a**) and prints on the standard
output the sequence of operations (`sa sb ss pa pb ra rb rr rra rrb rrr`) that
sorts stack **a** in ascending order, using an auxiliary stack **b**.

The program has four strategies:

| Flag          | Algorithm                    | Class (in number of operations) |
|---------------|------------------------------|---------------------------------|
| `--simple`    | Insertion sort               | O(n²)                           |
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

### Simple: insertion sort, O(n²)

1. `pb` everything except 3 numbers, and sort those 3 with at most 2
   operations.
2. For each number on top of **b**: find its place in **a** (the next larger
   number; if it is the new largest, the smallest), rotate **a** the shortest
   way until that number is on top, then `pa`.
3. Rotate **a** the shortest way until the smallest (index 0) is on top.

Complexity: each insertion costs at most n/2 rotations + 1 `pa`, done n times,
plus n `pb` → at most n²/2 + 2n = **O(n²)** operations. Memory: O(n) (the
nodes of both stacks).

Why insertion instead of selection: insertion only pays for how far each number
is from its neighbours in **a**, so on low-disorder lists it is much cheaper.
With 500 numbers and disorder just under 20%, selection sort reached ~23000
operations; insertion stays under ~10500 (the limit is 12000).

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

- **d < 0.2**: the list is almost in order. Insertion sort only pays for the
  distance between each number and its place in **a**, which is small when
  there is little disorder (≤ ~10500 ops for 500 numbers with d < 0.2).
  The worst case is still O(n²).
- **0.2 ≤ d < 0.5**: medium mess; chunks take advantage of numbers still being
  "in the right region" and cost O(n√n).
- **d ≥ 0.5**: very messy list; radix has a fixed cost (it does not depend on
  the initial order) and is O(n log n).
- **n ≤ 5**: the strategy (and the class shown by `--bench`) is still chosen
  by disorder, but every strategy then runs the simple sort (insertion around a
  3-element sort): at most 2 ops for 3 numbers and 11 for 5. For such a tiny n every class
  is a constant, so this does not change any complexity bound.

### Measured results (worst case over 20 random lists)

| Strategy | 100 numbers | 500 numbers |
|----------|-------------|-------------|
| simple   | 1664        | 33357       |
| medium   | 607         | 5092        |
| complex  | 1084        | 6784        |

Random lists have disorder ≈ 0.5, so adaptive uses complex on them.
`--simple` is O(n²), so with 500 random numbers it is expected to go above the
limit; adaptive never uses it there (only for d < 0.2, where it stays under
~10500 operations).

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
| `sort_simple.c`  | insertion sort                                 |
| `sort_medium.c`  | chunks                                         |
| `sort_complex.c` | radix                                          |
| `bench.c`        | `--bench` output                               |

## Contributions

- **csimoes**: Responsible for the input parsing, error and validation, disorder calculation and bench output.
- **direzend**: Responsible for the operations, algorithm implementation, index calculation and list manipulation. 

## Resources

- push_swap subject (42), version 1.2.
- [Introduction to Sorting Techniques - Geeks for Geeks](https://www.geeksforgeeks.org/dsa/introduction-to-sorting-algorithm/)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Insertion sort — Wikipedia](https://en.wikipedia.org/wiki/Insertion_sort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Big O notation — Geeks for Geeks](https://www.geeksforgeeks.org/dsa/analysis-algorithms-big-o-analysis/)

### AI usage

AI was used as a technical mentor throughout this project to:
* drafting the sorting algorithms, the `--bench` output
* Structure modular conversion functions to comply with 42's Norminette.
* Troubleshoot compilation.
* Draft and refine the `Makefile` and this `README.md`.
