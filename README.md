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

1. Chunk width `k = 1.5·√n`. While **a** has more than 3 numbers, look at
   its top:
   - one of the 3 largest → `ra` (they always stay in **a**);
   - index ≤ size of b → `pb` + `rb` (goes to the bottom of b);
   - index ≤ size of b + k → `pb` (stays on top of b);
   - otherwise → `ra`.
2. Sort the 3 numbers left in **a** (at most 2 operations).
3. Now **b** is "almost decreasing". The largest in **b** is always the index
   `size of b - 1`: rotate **b** the shortest way to it and `pa`.

Complexity: each full turn over **a** sends at least k elements to **b**, so
there are at most n/k turns of up to n rotations → O(n²/k) = O(n√n).
In phase 3, **b** is organized in ranges of size ~k, so the largest is O(√n)
positions away from the top or the bottom → n·O(√n). Total **O(n√n)**.
Memory: O(n).

### Complex: LSD radix sort, O(n log n)

1. Send to **b** every number except the 3 largest (`pb`; the 3 largest get
   `ra`), and sort the 3 left in **a** (at most 2 operations).
2. Radix on **b**, for each bit of the index (least significant first): go
   through all of **b**; bit 1 → `pa`, bit 0 → `rb`. If it is not the last
   bit, the ones sent to **a** come back with `pb`. Each pass is stable and
   puts bit 1 above bit 0, so after the last bit **b** is decreasing.
3. `pa` until **b** is empty.

Complexity: phase 1 is at most n operations. There are ⌈log₂ n⌉ passes, each
with n operations (`pa`/`rb`) and at most n `pb` → at most n + 2n·log₂ n =
**O(n log n)**. Memory: O(n).

### Adjustment: the 3 largest always stay in a

The subject says the adaptive mode must choose only by disorder, so there is
no "if n ≤ 5" anywhere. But the plain versions of chunks and radix are bad on
tiny lists (up to 11 and 10 operations for 3 numbers, 19 and 25 for 5), and
the evaluation expects small lists to be cheap. So both algorithms were
changed in the same way, for **every** n:

- the 3 largest numbers (indexes n-3, n-2, n-1) never go to **b**;
- once the others are in **b**, those 3 are sorted in **a** with the 2–3
  element sort (at most 2 operations);
- everything that comes back from **b** is smaller, so it goes on top of them
  and the final stack is sorted.

With 3 numbers nothing goes to **b** and only the small sort runs; with 5
numbers only 2 go to **b**. This is not a special case: it is the same step
for 3 or 500 numbers, and it costs O(n), so it does not change any complexity
class.

Why the radix now runs in **b**: the 3 largest are parked in **a**; if the
radix passes went through **a** they would be mixed with the other numbers
and break the order. Running the passes in **b** keeps them apart. The
direction is reversed (bit 1 → `pa`, bit 0 → `rb`), so **b** ends with the
largest on top and the final `pa`s build **a** in increasing order.

| Worst case       | 3 numbers | 5 numbers | 100 numbers | 500 numbers |
|------------------|-----------|-----------|-------------|-------------|
| chunks before    | 11        | 19        | 607         | 5092        |
| chunks after     | 2         | 11        | 601         | 5062        |
| radix before     | 10        | 25        | 1084        | 6784        |
| radix after      | 2         | 10        | 1118        | 7187        |

The radix gets a little more expensive on big lists (the extra pass that
moves numbers to **b** first), but stays well under the limits.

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
- **Small lists**: there is no special case for size; the choice depends only
  on disorder. Small lists stay cheap because chunks and radix always keep the
  3 largest numbers in **a** and sort them with at most 2 operations (a step
  done for every n). Worst cases: 2 operations for 3 numbers, 11 for 5.

### Measured results (worst case over 20 random lists)

| Strategy | 100 numbers | 500 numbers |
|----------|-------------|-------------|
| simple   | 1664        | 33357       |
| medium   | 601         | 5062        |
| complex  | 1118        | 7187        |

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
