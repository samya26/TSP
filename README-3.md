# Travelling Salesman Problem — Branch and Bound (C)

**SRM Institute of Science and Technology**  
Department of Networking Communication (NWC)  
**Authors:** Samya Chadha (RA2411028010030) · Pratham Akhare (RA2411028010020)  
**Faculty Guide:** Dr. Prabhu Chakkaravarthy  
**Unit IV — Design and Analysis of Algorithms**

---

## What is TSP?

The **Travelling Salesman Problem** asks:

> Given `n` cities and the travel cost between every pair of cities,
> find the **shortest possible route** that visits each city **exactly once**
> and returns to the starting city.

It is a classic **NP-hard** combinatorial optimization problem with real-world applications in logistics, routing, and scheduling.

---

## Approach: Branch and Bound

Instead of checking all `O(n!)` possible tours (brute force), this implementation uses **Branch and Bound**:

| Step | What happens |
|------|-------------|
| **Branch** | Build a state space tree — at each node, extend the path to an unvisited city |
| **Bound**  | Compute a lower bound for the remaining path cost |
| **Prune**  | If `lower_bound >= best_cost_so_far`, discard that branch entirely |
| **Backtrack** | Undo the last choice and try the next city |

### Lower Bound Formula
For each city, take its two cheapest outgoing edges.  
Sum all of them and divide by 2 (since each edge is shared by two cities).

```
LB = ceil( sum of two cheapest edges per city / 2 )
```

---

## Complexity

| Method | Time Complexity | Finds Optimal? |
|--------|----------------|----------------|
| Brute Force | O(n!) | Yes |
| Branch & Bound | O(n² × 2ⁿ) | Yes |
| Greedy Nearest Neighbour | O(n²) | No |

---

## Files

```
tsp_branch_and_bound.c    — Full implementation with 3 examples
README.md                 — This file
```

---

## How to Compile and Run

```bash
gcc -o tsp tsp_branch_and_bound.c
./tsp
```

No external libraries needed — only standard C.

---

## Examples Included

### Example 1 — Poster Example (4 Cities)

```
Cost Matrix:
     A   B   C   D
A  [ 0  10  15  20 ]
B  [10   0  35  25 ]
C  [15  35   0  30 ]
D  [20  25  30   0 ]

Optimal Tour : A -> B -> D -> C -> A
Total Cost   : 80
Pruning Rate : ~25%
```

### Example 2 — Real-Life Indian City Delivery (5 Cities)

```
Cities: Warehouse, Chennai, Bangalore, Hyderabad, Coimbatore
Distances in km (approximate)

Finds the shortest delivery route starting and ending
at the Warehouse, visiting all 4 cities exactly once.
```

### Example 3 — Asymmetric TSP (One-way roads)

```
Demonstrates TSP where road costs differ by direction
(city A → B costs 10, but B → A costs 20).
```

---

## Sample Output

```
=====================================================
  TRAVELLING SALESMAN PROBLEM
  Branch and Bound Implementation in C
  SRM Institute of Science and Technology
  By: Samya Chadha & Pratham Akhare
=====================================================

  [Tour Found] A->B->C->D->A  Cost = 95
  [Tour Found] A->B->D->C->A  Cost = 80  *** NEW BEST ***
  [Pruned] Partial path A->C -> LB=80 >= Best=80
  [Tour Found] A->D->B->C->A  Cost = 95

=====================================================
  RESULT
=====================================================
  Optimal Tour:
  Path : A -> B -> D -> C -> A
  Cost : 80

  Nodes Explored : 9
  Nodes Pruned   : 3
  Pruning Rate   : 25.0%
=====================================================
```

---

## Key Concepts Demonstrated

- **Hamiltonian Cycle** — visits every city exactly once and returns to start
- **State Space Tree** — all possible tour routes represented as a tree
- **Lower Bound Pruning** — avoids exploring paths that cannot improve the best tour
- **Backtracking** — undoes choices when a path is suboptimal

---

## Real-World Applications

- **UPS ORION** — saves 10M+ km/year using TSP-based route optimization
- **Google Maps** — multi-stop shortest route planning
- **PCB Manufacturing** — drill head path minimization
- **DNA Sequencing** — genome fragment ordering

---

## References

- Cormen, T. H. et al. — *Introduction to Algorithms* (CLRS)
- GeeksForGeeks — TSP Branch and Bound
- Wikipedia — Travelling Salesman Problem
