/*
 * ============================================================
 * DP_BACKTRACK_BB.H - Dynamic Programming, Backtracking,
 *                     and Branch & Bound Algorithms
 * Smart Food Inspector - DAA Project
 * ============================================================
 */
#ifndef DP_BACKTRACK_BB_H
#define DP_BACKTRACK_BB_H

#include "data.h"

/* ============================================================
 * DYNAMIC PROGRAMMING: 0/1 KNAPSACK
 * Recommend healthiest food combinations under calorie limit
 * Time: O(n*W)  Space: O(n*W)
 * ============================================================ */
void knapsackDP(void) {
    int capacity;
    printHeader("0/1 KNAPSACK - Healthy Meal Recommendation");

    /* Use only safe ingredients for meal recommendation */
    int safeIdx[MAX_INGREDIENTS], n = 0;
    for (int i = 0; i < numIngredients; i++) {
        if (myStricmp(ingredients[i].type, "Safe") == 0 && ingredients[i].calories > 0) {
            safeIdx[n++] = i;
        }
    }

    printf("  Available Safe Ingredients:\n");
    printf("  %-4s %-25s %-10s %-12s\n", "No.", "Ingredient", "Calories", "Health Score");
    printf("  %-4s %-25s %-10s %-12s\n", "----", "-------------------------", "----------", "------------");
    for (int i = 0; i < n; i++) {
        int idx = safeIdx[i];
        printf("  %-4d %-25s %-10d %-12d\n", i+1, ingredients[idx].name,
               ingredients[idx].calories, ingredients[idx].healthScore);
    }

    printf("\n  Enter calorie budget (e.g., 400): ");
    scanf("%d", &capacity);
    if (capacity <= 0 || capacity > 2000) { printf("  Invalid capacity.\n"); return; }

    /* DP table */
    int dp[25][2001]; /* max 25 safe items, max 2000 capacity */
    if (n > 24) n = 24;

    memset(dp, 0, sizeof(dp));

    for (int i = 1; i <= n; i++) {
        int idx = safeIdx[i - 1];
        int wt = ingredients[idx].calories;
        int val = ingredients[idx].healthScore;
        for (int w = 0; w <= capacity; w++) {
            dp[i][w] = dp[i - 1][w];
            if (wt <= w && dp[i - 1][w - wt] + val > dp[i][w])
                dp[i][w] = dp[i - 1][w - wt] + val;
        }
    }

    /* Backtrack to find selected items */
    printf("\n  Maximum Health Score: %d\n", dp[n][capacity]);
    printf("\n  Selected Ingredients for Best Meal:\n");
    printf("  %-25s %-10s %-12s\n", "Ingredient", "Calories", "Health Score");
    printf("  %-25s %-10s %-12s\n", "-------------------------", "----------", "------------");

    int w = capacity, totalCal = 0;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            int idx = safeIdx[i - 1];
            printf("  %-25s %-10d %-12d\n", ingredients[idx].name,
                   ingredients[idx].calories, ingredients[idx].healthScore);
            totalCal += ingredients[idx].calories;
            w -= ingredients[idx].calories;
        }
    }
    printf("\n  Total Calories Used: %d / %d\n", totalCal, capacity);
    printf("  Complexity: O(n*W) = O(%d * %d) = O(%d)\n", n, capacity, n * capacity);
}

/* ============================================================
 * BACKTRACKING: N-QUEENS PROBLEM
 * Demonstrates backtracking technique with food-themed output
 * Time: O(n!)  Space: O(n)
 * ============================================================ */
int isSafeQueen(int board[], int row, int col, int n) {
    for (int i = 0; i < col; i++) {
        if (board[i] == row || abs(board[i] - row) == abs(i - col))
            return 0;
    }
    return 1;
}

int nQueensSolve(int board[], int col, int n, int *count, int maxSolutions) {
    if (col == n) {
        (*count)++;
        if (*count <= maxSolutions) {
            printf("\n  Solution %d:\n  ", *count);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    printf("%s ", board[i] == j ? "Q " : ". ");
                }
                printf("\n  ");
            }
        }
        return 0;
    }
    for (int row = 0; row < n; row++) {
        if (isSafeQueen(board, row, col, n)) {
            board[col] = row;
            nQueensSolve(board, col + 1, n, count, maxSolutions);
        }
    }
    return 0;
}

void nQueensDemo(void) {
    int n;
    printHeader("N-QUEENS PROBLEM (Backtracking Demo)");
    printf("  The N-Queens problem places N queens on an NxN board\n");
    printf("  such that no two queens attack each other.\n\n");
    printf("  In food context: Place N food inspectors in an NxN\n");
    printf("  grid of food items so no two inspect the same row,\n");
    printf("  column, or diagonal.\n\n");
    printf("  Enter N (4-8): ");
    scanf("%d", &n);
    if (n < 4 || n > 8) { printf("  Please enter 4-8.\n"); return; }

    int board[8] = {0};
    int count = 0;
    nQueensSolve(board, 0, n, &count, 3); /* Show max 3 solutions */
    printf("\n  Total solutions for %d-Queens: %d\n", n, count);
    printf("  Complexity: O(%d!) = Exponential\n", n);
}

/* ============================================================
 * BACKTRACKING: SUM OF SUBSETS
 * Find safe ingredient combinations within calorie constraint
 * Time: O(2^n)  Space: O(n)
 * ============================================================ */
int subsetSolution[MAX_INGREDIENTS];
int subsetCount;

void subsetUtil(int calories[], const char names[][MAX_NAME], int n,
                int idx, int currentSum, int targetSum, int maxSolutions) {
    if (currentSum == targetSum) {
        subsetCount++;
        if (subsetCount <= maxSolutions) {
            printf("  Combination %d: ", subsetCount);
            for (int i = 0; i < idx; i++) {
                if (subsetSolution[i])
                    printf("%s(%dcal) ", names[i], calories[i]);
            }
            printf("= %d cal\n", targetSum);
        }
        return;
    }
    if (idx >= n || currentSum > targetSum) return;

    /* Include current item */
    subsetSolution[idx] = 1;
    subsetUtil(calories, names, n, idx + 1, currentSum + calories[idx], targetSum, maxSolutions);

    /* Exclude current item */
    subsetSolution[idx] = 0;
    subsetUtil(calories, names, n, idx + 1, currentSum, targetSum, maxSolutions);
}

void sumOfSubsets(void) {
    int target;
    printHeader("SUM OF SUBSETS - Safe Ingredient Combinations");

    /* Gather safe ingredients with calories > 0 */
    int calories[MAX_INGREDIENTS], n = 0;
    char names[MAX_INGREDIENTS][MAX_NAME];
    for (int i = 0; i < numIngredients; i++) {
        if (myStricmp(ingredients[i].type, "Safe") == 0 && ingredients[i].calories > 0) {
            calories[n] = ingredients[i].calories;
            strcpy(names[n], ingredients[i].name);
            n++;
        }
    }
    if (n > 15) n = 15; /* Limit for reasonable runtime */

    printf("  Safe Ingredients with Calories:\n");
    for (int i = 0; i < n; i++)
        printf("  %2d. %-25s %d cal\n", i+1, names[i], calories[i]);

    printf("\n  Enter target calories: ");
    scanf("%d", &target);

    subsetCount = 0;
    memset(subsetSolution, 0, sizeof(subsetSolution));
    printf("\n  Finding combinations that sum to %d calories...\n\n", target);
    subsetUtil(calories, names, n, 0, 0, target, 10); /* Show max 10 */

    if (subsetCount == 0) printf("  No exact combination found.\n");
    else printf("\n  Total combinations found: %d\n", subsetCount);
    printf("  Complexity: O(2^%d) = O(%d)\n", n, 1 << (n < 20 ? n : 20));
}

/* ============================================================
 * BRANCH AND BOUND: TRAVELLING SALESPERSON PROBLEM (TSP)
 * Optimize food delivery route
 * Time: O(n^2 * 2^n)  Space: O(n * 2^n)
 * ============================================================ */
#define TSP_MAX 6

void tspBranchBound(void) {
    printHeader("TSP - Optimal Food Delivery Route (Branch & Bound)");

    const char *cities[] = {"Restaurant", "House A", "House B", "House C", "House D", "House E"};
    int n = TSP_MAX;
    /* Distance matrix between delivery locations */
    int dist[TSP_MAX][TSP_MAX] = {
        { 0, 10, 15, 20, 25, 30},
        {10,  0, 35, 25, 20, 15},
        {15, 35,  0, 30, 10, 20},
        {20, 25, 30,  0, 15, 25},
        {25, 20, 10, 15,  0, 35},
        {30, 15, 20, 25, 35,  0}
    };

    printf("  Delivery Locations:\n");
    for (int i = 0; i < n; i++)
        printf("  %d. %s\n", i, cities[i]);

    printf("\n  Distance Matrix:\n    ");
    for (int i = 0; i < n; i++) printf("%-12s", cities[i]);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("  %s ", cities[i]);
        for (int j = 0; j < n; j++)
            printf("%-12d", dist[i][j]);
        printf("\n");
    }

    /* Brute-force TSP with pruning (small n so this is fine) */
    int bestPath[TSP_MAX], currentPath[TSP_MAX], visited[TSP_MAX];
    int bestCost = INF;

    /* Simple permutation-based approach with bound checking */
    currentPath[0] = 0;
    memset(visited, 0, sizeof(visited));
    visited[0] = 1;

    /* Generate permutations iteratively using stack-like approach */
    int stack[100][TSP_MAX + 2]; /* path + level + cost */
    int top = 0;

    /* Initialize: start from city 0, level 1, cost 0 */
    memcpy(stack[top], currentPath, sizeof(int) * TSP_MAX);
    stack[top][TSP_MAX] = 1; /* level */
    stack[top][TSP_MAX + 1] = 0; /* cost */
    top++;

    int iterations = 0;
    while (top > 0) {
        top--;
        int level = stack[top][TSP_MAX];
        int cost = stack[top][TSP_MAX + 1];
        int path[TSP_MAX];
        memcpy(path, stack[top], sizeof(int) * TSP_MAX);
        iterations++;

        if (level == n) {
            /* Complete tour: add return to start */
            int totalCost = cost + dist[path[level - 1]][path[0]];
            if (totalCost < bestCost) {
                bestCost = totalCost;
                memcpy(bestPath, path, sizeof(int) * TSP_MAX);
            }
            continue;
        }

        /* Try all unvisited cities */
        for (int i = n - 1; i >= 0; i--) {
            int inPath = 0;
            for (int j = 0; j < level; j++)
                if (path[j] == i) { inPath = 1; break; }
            if (inPath) continue;

            int newCost = cost + dist[path[level - 1]][i];
            /* Branch and Bound: prune if already worse */
            if (newCost < bestCost && top < 99) {
                memcpy(stack[top], path, sizeof(int) * TSP_MAX);
                stack[top][level] = i;
                stack[top][TSP_MAX] = level + 1;
                stack[top][TSP_MAX + 1] = newCost;
                top++;
            }
        }
    }

    printf("\n  Optimal Delivery Route:\n  ");
    for (int i = 0; i < n; i++)
        printf("%s -> ", cities[bestPath[i]]);
    printf("%s\n", cities[bestPath[0]]);
    printf("\n  Minimum Distance: %d km\n", bestCost);
    printf("  Iterations (with pruning): %d\n", iterations);
    printf("  Complexity: O(n^2 * 2^n) with pruning\n");
}

/* ============================================================
 * BRANCH AND BOUND: 0/1 KNAPSACK
 * Optimized ingredient selection using upper bounds
 * Time: O(2^n) worst  Space: O(n)
 * ============================================================ */

/* Structure for B&B node */
typedef struct {
    int level, profit, weight;
    float bound;
} BBNode;

float bbBound(int calories[], int healthScores[], int n, int level, int profit, int weight, int capacity) {
    if (weight >= capacity) return 0;
    float bound = profit;
    int totalWeight = weight;
    int j = level + 1;
    while (j < n && totalWeight + calories[j] <= capacity) {
        totalWeight += calories[j];
        bound += healthScores[j];
        j++;
    }
    if (j < n)
        bound += (float)(capacity - totalWeight) * healthScores[j] / calories[j];
    return bound;
}

void knapsackBranchBound(void) {
    int capacity;
    printHeader("0/1 KNAPSACK - Branch and Bound");

    int calories[MAX_INGREDIENTS], healthScores[MAX_INGREDIENTS], n = 0;
    char names[MAX_INGREDIENTS][MAX_NAME];
    for (int i = 0; i < numIngredients; i++) {
        if (myStricmp(ingredients[i].type, "Safe") == 0 && ingredients[i].calories > 0) {
            calories[n] = ingredients[i].calories;
            healthScores[n] = ingredients[i].healthScore;
            strcpy(names[n], ingredients[i].name);
            n++;
        }
    }
    if (n > 15) n = 15;

    printf("  Available items: %d safe ingredients\n", n);
    printf("  Enter calorie budget: ");
    scanf("%d", &capacity);

    /* Sort by value/weight ratio (descending) for better bounds */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            float r1 = (float)healthScores[j] / (calories[j] > 0 ? calories[j] : 1);
            float r2 = (float)healthScores[j+1] / (calories[j+1] > 0 ? calories[j+1] : 1);
            if (r1 < r2) {
                int tmp; char tmpN[MAX_NAME];
                tmp = calories[j]; calories[j] = calories[j+1]; calories[j+1] = tmp;
                tmp = healthScores[j]; healthScores[j] = healthScores[j+1]; healthScores[j+1] = tmp;
                strcpy(tmpN, names[j]); strcpy(names[j], names[j+1]); strcpy(names[j+1], tmpN);
            }
        }
    }

    /* B&B using queue (simplified) */
    BBNode queue[500];
    int front = 0, rear = 0;
    int maxProfit = 0, nodesExplored = 0;

    BBNode root = {-1, 0, 0, 0};
    root.bound = bbBound(calories, healthScores, n, -1, 0, 0, capacity);
    queue[rear++] = root;

    while (front < rear && front < 499) {
        BBNode curr = queue[front++];
        nodesExplored++;
        if (curr.level == n - 1) continue;

        int nextLevel = curr.level + 1;

        /* Include item */
        BBNode include = {nextLevel, curr.profit + healthScores[nextLevel],
                         curr.weight + calories[nextLevel], 0};
        if (include.weight <= capacity && include.profit > maxProfit)
            maxProfit = include.profit;
        include.bound = bbBound(calories, healthScores, n, nextLevel,
                               include.profit, include.weight, capacity);
        if (include.bound > maxProfit && include.weight <= capacity && rear < 499)
            queue[rear++] = include;

        /* Exclude item */
        BBNode exclude = {nextLevel, curr.profit, curr.weight, 0};
        exclude.bound = bbBound(calories, healthScores, n, nextLevel,
                               exclude.profit, exclude.weight, capacity);
        if (exclude.bound > maxProfit && rear < 499)
            queue[rear++] = exclude;
    }

    printf("\n  Maximum Health Score (B&B): %d\n", maxProfit);
    printf("  Nodes Explored: %d\n", nodesExplored);
    printf("  (Compare with DP Knapsack for same result with different approach)\n");
    printf("  Complexity: O(2^n) worst case, much better with pruning\n");
}

#endif /* DP_BACKTRACK_BB_H */
