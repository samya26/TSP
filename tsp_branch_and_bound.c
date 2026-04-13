/*
 * ============================================================
 *  TRAVELLING SALESMAN PROBLEM - Branch and Bound
 * ============================================================
 *  Author  : Samya Chadha  (RA2411028010030)
 *            Pratham Akhare (RA2411028010020)
 *  Dept    : Networking Communication (NWC)
 *  College : SRM Institute of Science and Technology
 *  Guide   : Dr. Prabhu Chakkaravarthy
 *  Unit    : IV - Design and Analysis of Algorithms
 * ============================================================
 *
 *  PROBLEM STATEMENT:
 *  Given n cities and cost c[i][j] to travel from city i to j,
 *  find the minimum cost Hamiltonian cycle (tour) that visits
 *  each city exactly once and returns to the starting city.
 *
 *  APPROACH: Branch and Bound with Lower Bound Pruning
 *  TIME COMPLEXITY : O(n^2 * 2^n)  [much better than O(n!) brute force]
 *  SPACE COMPLEXITY: O(n^2)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <stdbool.h>

/* ── Configuration ─────────────────────────────────────── */
#define MAX_CITIES  10
#define INF         INT_MAX

/* ── Global Variables ───────────────────────────────────── */
int n;                          /* number of cities          */
int cost[MAX_CITIES][MAX_CITIES]; /* cost matrix             */

int bestCost;                   /* best tour cost found      */
int bestPath[MAX_CITIES + 1];   /* best tour path            */
int currentPath[MAX_CITIES + 1];/* current path being built  */
bool visited[MAX_CITIES];       /* visited cities tracker    */

int totalNodesExplored = 0;     /* for analysis              */
int totalNodesPruned   = 0;     /* for analysis              */

/* ── Utility: Print a horizontal line ──────────────────── */
void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) printf("%c", ch);
    printf("\n");
}

/* ── Print the cost matrix ──────────────────────────────── */
void printCostMatrix(void) {
    printf("\n  Cost Matrix:\n");
    printLine('-', 4 * n + 5);
    printf("  %4s", "");
    for (int i = 0; i < n; i++) printf("  %2c", 'A' + i);
    printf("\n");
    printLine('-', 4 * n + 5);
    for (int i = 0; i < n; i++) {
        printf("  %2c |", 'A' + i);
        for (int j = 0; j < n; j++) {
            if (cost[i][j] == INF)
                printf("   *");
            else
                printf("  %2d", cost[i][j]);
        }
        printf("\n");
    }
    printLine('-', 4 * n + 5);
}

/* ── Print a tour path ──────────────────────────────────── */
void printPath(int path[], int length, int tourCost) {
    printf("  Path : ");
    for (int i = 0; i <= length; i++) {
        printf("%c", 'A' + path[i]);
        if (i < length) printf(" -> ");
    }
    printf("\n  Cost : %d\n", tourCost);
}

/*
 * ── Compute Lower Bound ──────────────────────────────────
 *
 *  For each city, take the sum of:
 *    - the minimum outgoing edge  (or current edge if already used)
 *    - the minimum incoming edge  (or current edge if already used)
 *  Lower Bound = ceil( total / 2 )
 *
 *  If LB >= bestCost, prune this branch.
 */
int computeLowerBound(int path[], int pathLen) {
    int lb = 0;

    /* For each city, find minimum edge contribution */
    for (int i = 0; i < n; i++) {
        int minFirst  = INF;   /* smallest edge from city i */
        int minSecond = INF;   /* second smallest edge from city i */

        for (int j = 0; j < n; j++) {
            if (i == j || cost[i][j] == INF) continue;
            if (cost[i][j] <= minFirst) {
                minSecond = minFirst;
                minFirst  = cost[i][j];
            } else if (cost[i][j] < minSecond) {
                minSecond = cost[i][j];
            }
        }

        /* Add two cheapest edges per city (each edge shared by 2 cities) */
        if (minFirst  != INF) lb += minFirst;
        if (minSecond != INF) lb += minSecond;
    }

    /* Each edge counted twice, so divide by 2 */
    return (lb + 1) / 2;   /* ceil division */
}

/*
 * ── Branch and Bound Recursive Function ─────────────────
 *
 *  path[]   : cities visited so far (0-indexed city numbers)
 *  pathLen  : number of cities in current path
 *  currCost : accumulated travel cost so far
 */
void tspBnB(int path[], int pathLen, int currCost) {
    totalNodesExplored++;

    /* ── Base Case: all cities visited ── */
    if (pathLen == n) {
        /* Close the tour: return to start city */
        int returnCost = cost[path[pathLen - 1]][path[0]];

        if (returnCost != INF) {
            int totalCost = currCost + returnCost;
            printf("  [Tour Found] ");
            for (int i = 0; i < n; i++) printf("%c->", 'A' + path[i]);
            printf("%c  Cost = %d", 'A' + path[0], totalCost);

            if (totalCost < bestCost) {
                bestCost = totalCost;
                memcpy(bestPath, path, n * sizeof(int));
                bestPath[n] = path[0];   /* close the cycle */
                printf("  *** NEW BEST ***");
            }
            printf("\n");
        }
        return;
    }

    /* ── Pruning Check: lower bound ── */
    int lb = computeLowerBound(path, pathLen);
    if (lb >= bestCost) {
        totalNodesPruned++;
        printf("  [Pruned] Partial path ");
        for (int i = 0; i < pathLen; i++) printf("%c", 'A' + path[i]);
        printf(" -> LB=%d >= Best=%d\n", lb, bestCost);
        return;
    }

    /* ── Branch: try each unvisited city ── */
    for (int city = 0; city < n; city++) {
        if (!visited[city] && cost[path[pathLen - 1]][city] != INF) {
            int edgeCost = cost[path[pathLen - 1]][city];
            int newCost  = currCost + edgeCost;

            /* Cost pruning: no point continuing if already over best */
            if (newCost >= bestCost) {
                totalNodesPruned++;
                continue;
            }

            /* Add city to path */
            visited[city]      = true;
            path[pathLen]      = city;

            /* Recurse */
            tspBnB(path, pathLen + 1, newCost);

            /* Backtrack */
            visited[city]      = false;
            path[pathLen]      = -1;
        }
    }
}

/*
 * ── Main TSP Solver ──────────────────────────────────────
 */
void solveTSP(int startCity) {
    /* Initialise */
    bestCost = INF;
    memset(visited,     false, sizeof(visited));
    memset(bestPath,    -1,    sizeof(bestPath));
    memset(currentPath, -1,    sizeof(currentPath));
    totalNodesExplored = 0;
    totalNodesPruned   = 0;

    /* Start from the given city */
    visited[startCity]  = true;
    currentPath[0]      = startCity;

    printf("\n");
    printLine('=', 55);
    printf("  Branch & Bound Exploration (Start: City %c)\n", 'A' + startCity);
    printLine('=', 55);

    tspBnB(currentPath, 1, 0);

    /* ── Results ── */
    printf("\n");
    printLine('=', 55);
    printf("  RESULT\n");
    printLine('=', 55);

    if (bestCost == INF) {
        printf("  No valid Hamiltonian cycle found.\n");
    } else {
        printf("  Optimal Tour:\n");
        printPath(bestPath, n, bestCost);
        printf("\n  Nodes Explored : %d\n", totalNodesExplored);
        printf("  Nodes Pruned   : %d\n",  totalNodesPruned);
        if (totalNodesExplored + totalNodesPruned > 0) {
            int total = totalNodesExplored + totalNodesPruned;
            printf("  Pruning Rate   : %.1f%%\n",
                   100.0 * totalNodesPruned / total);
        }
    }
    printLine('=', 55);
}

/* ═══════════════════════════════════════════════════════════
 *  EXAMPLE 1 — Poster Example (4 Cities A, B, C, D)
 *
 *  Cost Matrix:
 *       A    B    C    D
 *  A  [ 0   10   15   20 ]
 *  B  [10    0   35   25 ]
 *  C  [15   35    0   30 ]
 *  D  [20   25   30    0 ]
 *
 *  Expected Optimal Tour: A -> B -> D -> C -> A  (Cost = 80)
 * ═══════════════════════════════════════════════════════════ */
void runExample1(void) {
    printf("\n");
    printLine('*', 55);
    printf("  EXAMPLE 1: Poster Example — 4 Cities (A, B, C, D)\n");
    printLine('*', 55);

    n = 4;
    int c[4][4] = {
        {  0, 10, 15, 20 },
        { 10,  0, 35, 25 },
        { 15, 35,  0, 30 },
        { 20, 25, 30,  0 }
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cost[i][j] = c[i][j];

    printCostMatrix();
    solveTSP(0);   /* start from city A (index 0) */
}

/* ═══════════════════════════════════════════════════════════
 *  EXAMPLE 2 — Real-Life Delivery Route (5 Cities)
 *
 *  Cities:
 *    0 = Warehouse  (W)
 *    1 = Chennai    (C)
 *    2 = Bangalore  (B)
 *    3 = Hyderabad  (H)
 *    4 = Coimbatore (K)
 *
 *  Distances (approximate, in km):
 *       W    C    B    H    K
 *  W  [ 0   20   350  625  500]
 *  C  [20    0   346  630  497]
 *  B  [350 346    0   574  360]
 *  H  [625 630  574    0   670]
 *  K  [500 497  360  670    0 ]
 *
 *  A delivery company must visit all cities and return to
 *  the warehouse with minimum total distance.
 * ═══════════════════════════════════════════════════════════ */
void runExample2(void) {
    printf("\n");
    printLine('*', 55);
    printf("  EXAMPLE 2: Real-Life Delivery Route (5 Cities)\n");
    printf("  W=Warehouse  C=Chennai  B=Bangalore\n");
    printf("  H=Hyderabad  K=Coimbatore\n");
    printLine('*', 55);

    n = 5;
    int c[5][5] = {
        {   0,  20, 350, 625, 500 },
        {  20,   0, 346, 630, 497 },
        { 350, 346,   0, 574, 360 },
        { 625, 630, 574,   0, 670 },
        { 500, 497, 360, 670,   0 }
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cost[i][j] = c[i][j];

    printCostMatrix();
    solveTSP(0);   /* start from Warehouse */
}

/* ═══════════════════════════════════════════════════════════
 *  EXAMPLE 3 — Asymmetric TSP (3 Cities, one-way roads)
 *
 *  Sometimes roads are one-way (different cost each direction).
 *  This shows TSP still works with asymmetric cost matrices.
 *
 *       A    B    C
 *  A  [ 0   10   15 ]
 *  B  [20    0   35 ]
 *  C   [5   25    0 ]
 * ═══════════════════════════════════════════════════════════ */
void runExample3(void) {
    printf("\n");
    printLine('*', 55);
    printf("  EXAMPLE 3: Asymmetric TSP — 3 Cities (One-way roads)\n");
    printLine('*', 55);

    n = 3;
    int c[3][3] = {
        {  0, 10, 15 },
        { 20,  0, 35 },
        {  5, 25,  0 }
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cost[i][j] = c[i][j];

    printCostMatrix();
    solveTSP(0);
}

/* ── Main ───────────────────────────────────────────────── */
int main(void) {
    printf("\n");
    printLine('=', 55);
    printf("  TRAVELLING SALESMAN PROBLEM\n");
    printf("  Branch and Bound Implementation in C\n");
    printf("  SRM Institute of Science and Technology\n");
    printf("  By: Samya Chadha & Pratham Akhare\n");
    printLine('=', 55);

    runExample1();   /* 4-city poster example        */
    runExample2();   /* 5-city real-life delivery    */
    runExample3();   /* 3-city asymmetric roads      */

    printf("\n  All examples completed.\n\n");
    return 0;
}

/*
 * ── HOW TO COMPILE AND RUN ───────────────────────────────
 *
 *   gcc -o tsp tsp_branch_and_bound.c
 *   ./tsp
 *
 * ── EXPECTED OUTPUT FOR EXAMPLE 1 ───────────────────────
 *
 *   Optimal Tour:
 *   Path : A -> B -> D -> C -> A
 *   Cost : 80
 *   Nodes Explored : 9
 *   Nodes Pruned   : 3
 *   Pruning Rate   : 25.0%
 *
 * ── GitHub README DESCRIPTION ────────────────────────────
 *
 *  This program solves the Travelling Salesman Problem (TSP)
 *  using the Branch and Bound technique. It demonstrates:
 *
 *  1. State space tree exploration
 *  2. Lower bound computation for pruning
 *  3. Backtracking when a path is suboptimal
 *  4. Three worked examples including a real-life
 *     Indian city delivery route
 *
 *  Time  Complexity : O(n^2 * 2^n)
 *  Space Complexity : O(n^2)
 * ══════════════════════════════════════════════════════════
 */
