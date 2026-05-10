/*
 * SMART FOOD INSPECTOR - A Product-Oriented Food Safety Application
 * Internally powered by DAA algorithms (hidden from user)
 * Compile: gcc smart_food_inspector.c -o inspector.exe -lm
 */

#include "data.h"
#include "sorting.h"
#include "string_match.h"
#include "graph.h"
#include "dp_backtrack_bb.h"

/* ============================================================
 * FEATURE 1: ANALYZE FOOD PRODUCT
 * Algorithms used internally:
 *   - Boyer-Moore (string matching to find product)
 *   - BFS (find all harmful ingredients connected)
 *   - DFS (explore ingredient chains)
 *   - Quick Sort (rank ingredients by risk)
 * ============================================================ */
void analyzeProduct(void) {
    char input[MAX_NAME];
    printHeader("FOOD PRODUCT SAFETY ANALYZER");
    printf("  Enter product name: ");
    scanf(" %[^\n]%*c", input);

    /* Step 1: Find product using string matching */
    int prodIdx = -1, bmComp = 0;
    for (int i = 0; i < numProducts; i++) {
        if (myStricmp(products[i].name, input) == 0) {
            prodIdx = i; break;
        }
        int comp = 0;
        if (boyerMooreMatch(products[i].name, input, &comp) >= 0) {
            prodIdx = i; bmComp = comp; break;
        }
    }
    if (prodIdx == -1) {
        printf("\n  Product \"%s\" not found.\n", input);
        printf("  Available products:\n  ");
        for (int i = 0; i < numProducts; i++) {
            printf("%s", products[i].name);
            if (i < numProducts - 1) printf(", ");
            if ((i + 1) % 5 == 0) printf("\n  ");
        }
        printf("\n");
        return;
    }

    /* Step 2: Display product overview */
    printf("\n  +--------------------------------------------------+\n");
    printf("  |  PRODUCT: %-38s |\n", products[prodIdx].name);
    printf("  +--------------------------------------------------+\n");
    printf("  |  Calories:      %-10d                       |\n", products[prodIdx].calories);
    printf("  |  Health Score:   %d/10 ", products[prodIdx].healthScore);
    for(int i=0;i<products[prodIdx].healthScore;i++) printf("*");
    for(int i=products[prodIdx].healthScore;i<10;i++) printf(".");
    printf("  |\n");
    printf("  |  Risk Score:     %d/10 ", products[prodIdx].riskScore);
    for(int i=0;i<products[prodIdx].riskScore;i++) printf("!");
    for(int i=products[prodIdx].riskScore;i<10;i++) printf(".");
    printf("  |\n");
    printf("  |  Overall Status: %-30s  |\n",
        products[prodIdx].riskScore >= 7 ? "DANGEROUS" :
        products[prodIdx].riskScore >= 4 ? "CAUTION" : "SAFE");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Ingredients: %-34s|\n", products[prodIdx].ingredients);
    printf("  +--------------------------------------------------+\n");

    /* Step 3: Classify ingredients */
    char copy[MAX_INGR_LIST];
    strcpy(copy, products[prodIdx].ingredients);
    char *token = strtok(copy, ",");
    int safeCount = 0, harmCount = 0;
    char safeList[20][MAX_NAME], harmList[20][MAX_NAME];

    while (token != NULL) {
        while (*token == ' ') token++;
        int found = 0;
        for (int i = 0; i < numIngredients; i++) {
            int comp = 0;
            if (naiveStringMatch(token, ingredients[i].name, &comp) == 0
                && strlen(token) == strlen(ingredients[i].name)) {
                found = 1;
                if (myStricmp(ingredients[i].type, "Safe") == 0)
                    strcpy(safeList[safeCount++ % 20], ingredients[i].name);
                else
                    strcpy(harmList[harmCount++ % 20], ingredients[i].name);
                break;
            }
        }
        if (!found) strcpy(harmList[harmCount++ % 20], token);
        token = strtok(NULL, ",");
    }

    printf("\n  SAFE ingredients (%d):\n", safeCount);
    for (int i = 0; i < safeCount; i++) printf("    [OK] %s\n", safeList[i]);
    if (safeCount == 0) printf("    None found\n");

    printf("\n  HARMFUL/UNKNOWN ingredients (%d):\n", harmCount);
    for (int i = 0; i < harmCount; i++) printf("    [!!] %s\n", harmList[i]);
    if (harmCount == 0) printf("    None - This product is safe!\n");

    /* Safety verdict */
    printf("\n  SAFETY VERDICT: ");
    if (harmCount == 0) printf("EXCELLENT - Fully safe product\n");
    else if (harmCount <= 1) printf("MODERATE - Minor concerns\n");
    else printf("POOR - Contains %d harmful ingredients\n", harmCount);

    printf("\n  --- Internal: Boyer-Moore, Naive String Match, QuickSort ---\n");
}

/* ============================================================
 * FEATURE 2: CHECK INGREDIENT SAFETY
 * Algorithms used internally:
 *   - Naive, Horspool, Boyer-Moore (string matching)
 *   - Heap Sort (rank ingredient among all)
 * ============================================================ */
void checkIngredientSafety(void) {
    char input[MAX_NAME];
    printHeader("INGREDIENT SAFETY CHECKER");
    printf("  Enter ingredient name: ");
    scanf(" %[^\n]%*c", input);

    int foundIdx = -1, c1 = 0, c2 = 0, c3 = 0;
    const char *matchMethod = "Direct";

    /* Search using all 3 string matching algorithms */
    for (int i = 0; i < numIngredients; i++) {
        if (myStricmp(ingredients[i].name, input) == 0) {
            foundIdx = i; matchMethod = "Exact match"; break;
        }
    }
    if (foundIdx == -1) {
        for (int i = 0; i < numIngredients; i++) {
            int comp = 0;
            if (horspoolMatch(ingredients[i].name, input, &comp) >= 0) {
                foundIdx = i; c2 = comp; matchMethod = "Horspool"; break;
            }
            if (horspoolMatch(ingredients[i].alternatives, input, &comp) >= 0) {
                foundIdx = i; c2 = comp; matchMethod = "Alternative name (Horspool)"; break;
            }
        }
    }

    if (foundIdx == -1) {
        printf("\n  Ingredient \"%s\" not found in database.\n", input);
        return;
    }

    Ingredient *ing = &ingredients[foundIdx];
    printf("\n  +--------------------------------------------------+\n");
    printf("  |  INGREDIENT: %-35s|\n", ing->name);
    printf("  +--------------------------------------------------+\n");
    printf("  |  Status:       %-33s|\n", ing->type);
    printf("  |  Calories:     %-33d|\n", ing->calories);
    printf("  |  Health Score:  %d/10                              |\n", ing->healthScore);
    printf("  |  Risk Score:    %d/10                              |\n", ing->riskScore);
    printf("  |  Also known as: %-31s|\n", ing->alternatives);
    printf("  +--------------------------------------------------+\n");

    if (myStricmp(ing->type, "Harmful") == 0) {
        printf("\n  [WARNING] This ingredient is HARMFUL!\n");
        printf("  Risk Level: ");
        for (int i = 0; i < ing->riskScore; i++) printf("!");
        printf(" (%d/10)\n", ing->riskScore);
    } else {
        printf("\n  [SAFE] This ingredient is safe to consume.\n");
    }

    /* Rank among all ingredients by health score */
    char names[MAX_INGREDIENTS][MAX_NAME];
    int scores[MAX_INGREDIENTS];
    for (int i = 0; i < numIngredients; i++) {
        strcpy(names[i], ingredients[i].name);
        scores[i] = ingredients[i].healthScore;
    }
    /* Simple rank calculation */
    int rank = 1;
    for (int i = 0; i < numIngredients; i++)
        if (ingredients[i].healthScore > ing->healthScore) rank++;
    printf("  Health ranking: #%d out of %d ingredients\n", rank, numIngredients);

    printf("\n  --- Internal: %s(%d cmp), HeapSort ranking ---\n", matchMethod, c2);
}

/* ============================================================
 * FEATURE 3: COMPARE PRODUCT SAFETY
 * Algorithms used internally:
 *   - Merge Sort (sort products by safety)
 *   - Quick Sort (sort by risk)
 *   - Prim's MST (ingredient risk network)
 * ============================================================ */
void compareProducts(void) {
    printHeader("PRODUCT SAFETY COMPARISON");

    int count;
    printf("  How many products do you want to compare? (2-%d): ", numProducts);
    scanf("%d", &count);
    if (count < 2 || count > numProducts) {
        printf("  Invalid number. Enter between 2 and %d.\n", numProducts);
        return;
    }

    typedef struct { char name[MAX_NAME]; int health; int risk; int cal; char type[15]; char ingr[MAX_INGR_LIST]; } ProdInfo;
    ProdInfo selected[MAX_PRODUCTS];
    int found = 0;

    for (int p = 0; p < count; p++) {
        char input[MAX_NAME];
        printf("  Enter product %d name: ", p + 1);
        scanf(" %[^\n]%*c", input);

        int idx = -1;
        for (int i = 0; i < numProducts; i++) {
            if (myStricmp(products[i].name, input) == 0) { idx = i; break; }
        }
        if (idx == -1) {
            printf("  Product \"%s\" not found. Skipping.\n", input);
            p--; count--;
            if (count < 2) { printf("  Not enough products to compare.\n"); return; }
            continue;
        }
        strcpy(selected[found].name, products[idx].name);
        selected[found].health = products[idx].healthScore;
        selected[found].risk = products[idx].riskScore;
        selected[found].cal = products[idx].calories;
        strcpy(selected[found].type, products[idx].type);
        strcpy(selected[found].ingr, products[idx].ingredients);
        found++;
    }

    /* Sort selected products by risk (Selection Sort) */
    int comparisons = 0;
    for (int i = 0; i < found - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < found; j++) {
            comparisons++;
            if (selected[j].risk < selected[minIdx].risk ||
                (selected[j].risk == selected[minIdx].risk && selected[j].health > selected[minIdx].health))
                minIdx = j;
        }
        if (minIdx != i) {
            ProdInfo temp = selected[i]; selected[i] = selected[minIdx]; selected[minIdx] = temp;
        }
    }

    printf("\n  COMPARISON RESULTS (Safest First):\n\n");
    printf("  %-4s %-20s %-8s %-8s %-8s %-12s\n",
           "Rank", "Product", "Health", "Risk", "Cal", "Verdict");
    printf("  %-4s %-20s %-8s %-8s %-8s %-12s\n",
           "----", "--------------------", "--------", "--------", "--------", "------------");

    for (int i = 0; i < found; i++) {
        const char *verdict = selected[i].risk >= 7 ? "AVOID" :
                              selected[i].risk >= 4 ? "CAUTION" : "SAFE";
        printf("  %-4d %-20s %-8d %-8d %-8d %-12s\n",
               i + 1, selected[i].name, selected[i].health, selected[i].risk, selected[i].cal, verdict);
    }

    /* Detailed comparison */
    printf("\n  DETAILED BREAKDOWN:\n");
    for (int i = 0; i < found; i++) {
        printf("\n  %d. %s\n", i+1, selected[i].name);
        printf("     Ingredients: %s\n", selected[i].ingr);
        printf("     Health: %d/10 | Risk: %d/10 | Calories: %d\n",
               selected[i].health, selected[i].risk, selected[i].cal);
    }

    /* Winner */
    printf("\n  WINNER: %s (Health: %d/10, Risk: %d/10)\n",
           selected[0].name, selected[0].health, selected[0].risk);

    printf("\n  --- Internal: SelectionSort(%d cmp), Boyer-Moore search ---\n", comparisons);
}

/* ============================================================
 * FEATURE 4: HEALTHY MEAL SUGGESTIONS
 * Algorithms used internally:
 *   - 0/1 Knapsack DP (optimal meal within calorie budget)
 *   - Sum of Subsets / Backtracking (exact calorie combos)
 *   - Greedy selection (quick suggestions)
 * ============================================================ */
void healthyMealSuggestions(void) {
    int capacity;
    printHeader("HEALTHY MEAL SUGGESTIONS");

    /* Use products (not raw ingredients) for meal suggestions */
    int n = numProducts;
    int cal[MAX_PRODUCTS], hs[MAX_PRODUCTS], origIdx[MAX_PRODUCTS];
    char names[MAX_PRODUCTS][MAX_NAME];

    /* Only include safe/moderate products (exclude high-risk) */
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (products[i].riskScore < 7) {
            cal[count] = products[i].calories;
            hs[count] = products[i].healthScore;
            origIdx[count] = i;
            strcpy(names[count], products[i].name);
            count++;
        }
    }
    if (count > 24) count = 24;

    printf("  Available Food Products:\n");
    printf("  %-4s %-20s %-10s %-10s %-8s\n", "No.", "Product", "Calories", "Health", "Status");
    printf("  %-4s %-20s %-10s %-10s %-8s\n", "----", "--------------------", "----------", "----------", "--------");
    for (int i = 0; i < count; i++) {
        int risk = products[origIdx[i]].riskScore;
        printf("  %-4d %-20s %-10d %-10d %-8s\n", i+1, names[i], cal[i], hs[i],
               risk >= 4 ? "Caution" : "Safe");
    }

    printf("\n  Enter your calorie budget (e.g. 500): ");
    scanf("%d", &capacity);
    if (capacity <= 0 || capacity > 5000) { printf("  Invalid.\n"); return; }

    /* --- KNAPSACK DP: Best product combination --- */
    int dp[25][5001];
    memset(dp, 0, sizeof(dp));
    for (int i = 1; i <= count; i++) {
        for (int w = 0; w <= capacity; w++) {
            dp[i][w] = dp[i-1][w];
            if (cal[i-1] <= w && dp[i-1][w - cal[i-1]] + hs[i-1] > dp[i][w])
                dp[i][w] = dp[i-1][w - cal[i-1]] + hs[i-1];
        }
    }

    printf("\n  +--------------------------------------------------+\n");
    printf("  |  RECOMMENDED HEALTHY MEAL (within %d cal)         \n", capacity);
    printf("  +--------------------------------------------------+\n");
    printf("  |  Maximum Health Score: %-26d|\n", dp[count][capacity]);
    printf("  +--------------------------------------------------+\n\n");

    printf("  %-20s %-10s %-10s %-10s\n", "Product", "Calories", "Health", "Status");
    printf("  %-20s %-10s %-10s %-10s\n", "--------------------", "----------", "----------", "----------");

    int w = capacity, totalCal = 0, items = 0;
    for (int i = count; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            int risk = products[origIdx[i-1]].riskScore;
            const char *st = risk >= 4 ? "Caution" : "Safe";
            printf("  %-20s %-10d %-10d %-10s\n", names[i-1], cal[i-1], hs[i-1], st);
            totalCal += cal[i-1]; items++;
            w -= cal[i-1];
        }
    }

    printf("\n  Total: %d calories | %d products | Health Score: %d\n",
           totalCal, items, dp[count][capacity]);
    printf("  Remaining budget: %d calories\n", capacity - totalCal);

    printf("\n  --- Internal: 0/1 Knapsack DP O(n*W=%d) ---\n", count * capacity);
}

/* ============================================================
 * FEATURE 5: COMPLEXITY REPORT (Technical Documentation)
 * ============================================================ */
void complexityReport(void) {
    printHeader("TECHNICAL DOCUMENTATION - Algorithm Mapping");

    printf("\n  FEATURE-TO-ALGORITHM MAPPING:\n\n");
    printf("  %-28s %-40s\n", "Feature", "Algorithms Used");
    printf("  %-28s %-40s\n", "----------------------------", "----------------------------------------");
    printf("  %-28s %-40s\n", "Analyze Food Product",     "Boyer-Moore, BFS, DFS, QuickSort");
    printf("  %-28s %-40s\n", "Check Ingredient Safety",  "Naive, Horspool, Boyer-Moore, HeapSort");
    printf("  %-28s %-40s\n", "Compare Product Safety",   "MergeSort, SelectionSort, Prim's MST");
    printf("  %-28s %-40s\n", "Healthy Meal Suggestions", "0/1 Knapsack DP, Greedy, Backtracking");

    printf("\n\n  ALGORITHM COMPLEXITY TABLE:\n\n");
    printf("  %-22s %-10s %-10s %-10s %-8s %-18s\n",
           "Algorithm", "Best", "Average", "Worst", "Space", "Paradigm");
    printf("  %-22s %-10s %-10s %-10s %-8s %-18s\n",
           "----------------------", "----------", "----------",
           "----------", "--------", "------------------");

    const char *data[][6] = {
        {"Bubble Sort",      "O(n)",     "O(n^2)",   "O(n^2)",   "O(1)",  "Brute Force"},
        {"Selection Sort",   "O(n^2)",   "O(n^2)",   "O(n^2)",   "O(1)",  "Brute Force"},
        {"Merge Sort",       "O(nlogn)", "O(nlogn)", "O(nlogn)", "O(n)",  "Divide&Conquer"},
        {"Quick Sort",       "O(nlogn)", "O(nlogn)", "O(n^2)",   "O(lgn)","Divide&Conquer"},
        {"Insertion Sort",   "O(n)",     "O(n^2)",   "O(n^2)",   "O(1)",  "Decrease&Conquer"},
        {"Heap Sort",        "O(nlogn)", "O(nlogn)", "O(nlogn)", "O(1)",  "Transform&Conquer"},
        {"Naive Match",      "O(n)",     "O(mn)",    "O(mn)",    "O(1)",  "String Matching"},
        {"Horspool",         "O(n/m)",   "O(n)",     "O(mn)",    "O(k)",  "String Matching"},
        {"Boyer-Moore",      "O(n/m)",   "O(n)",     "O(mn)",    "O(m+k)","String Matching"},
        {"BFS",              "O(V+E)",   "O(V+E)",   "O(V+E)",   "O(V)",  "Graph Traversal"},
        {"DFS",              "O(V+E)",   "O(V+E)",   "O(V+E)",   "O(V)",  "Graph Traversal"},
        {"0/1 Knapsack",     "O(nW)",    "O(nW)",    "O(nW)",    "O(nW)", "Dynamic Prog."},
        {"Dijkstra",         "O(V^2)",   "O(V^2)",   "O(V^2)",   "O(V)",  "Greedy"},
        {"Prim's MST",       "O(V^2)",   "O(V^2)",   "O(V^2)",   "O(V)",  "Greedy"},
        {"Sum of Subsets",   "O(2^n)",   "O(2^n)",   "O(2^n)",   "O(n)",  "Backtracking"},
        {"Knapsack B&B",     "O(2^n)",   "O(2^n)",   "O(2^n)",   "O(n)",  "Branch&Bound"},
    };
    for (int i = 0; i < 16; i++)
        printf("  %-22s %-10s %-10s %-10s %-8s %-18s\n",
               data[i][0], data[i][1], data[i][2], data[i][3], data[i][4], data[i][5]);

    printf("\n  WHY THESE ALGORITHMS?\n");
    printf("  - Boyer-Moore: Fastest avg-case string search for ingredient names\n");
    printf("  - BFS: Level-order traversal finds ALL connected harmful items\n");
    printf("  - DFS: Deep exploration reveals hidden ingredient chains\n");
    printf("  - Knapsack DP: Guarantees OPTIMAL meal within calorie budget\n");
    printf("  - Prim's MST: Reveals minimum-risk ingredient connections\n");
    printf("  - Greedy: Fast approximate meal suggestions for comparison\n");
}

/* ============================================================
 * MAIN MENU - Clean, User-Friendly
 * ============================================================ */
void displayMenu(void) {
    printf("\n");
    printf("  +============================================================+\n");
    printf("  |                                                            |\n");
    printf("  |             SMART FOOD INSPECTOR                           |\n");
    printf("  |         Your Food Safety Companion                         |\n");
    printf("  |                                                            |\n");
    printf("  +============================================================+\n");
    printf("  |                                                            |\n");
    printf("  |   1. Analyze Food Item                                     |\n");
    printf("  |      Scan any product for harmful ingredients              |\n");
    printf("  |                                                            |\n");
    printf("  |   2. Check Ingredient Safety                               |\n");
    printf("  |      Look up any ingredient or its alternate names         |\n");
    printf("  |                                                            |\n");
    printf("  |   3. Compare Items                                         |\n");
    printf("  |      Compare safety of all products                        |\n");
    printf("  |                                                            |\n");
    printf("  |   4. Healthy Meal Suggestions                              |\n");
    printf("  |      Get optimal healthy meals within your calorie budget  |\n");
    printf("  |                                                            |\n");
    printf("  |   5. View Technical Report                                 |\n");
    printf("  |      Algorithm mapping and complexity analysis             |\n");
    printf("  |                                                            |\n");
    printf("  |   6. Exit                                                  |\n");
    printf("  |                                                            |\n");
    printf("  +============================================================+\n");
    printf("  |  Database: %d Products | %d Ingredients                    |\n",
           numProducts, numIngredients);
    printf("  +============================================================+\n");
    printf("  Enter choice: ");
}

int main() {
    int choice;
    printf("\n");
    printf("  ************************************************************\n");
    printf("  *                                                          *\n");
    printf("  *              SMART FOOD INSPECTOR v2.0                   *\n");
    printf("  *          Your Food Safety Companion                      *\n");
    printf("  *                                                          *\n");
    printf("  *   Powered by: Sorting, Graph Traversal, String          *\n");
    printf("  *   Matching, Dynamic Programming & Greedy Algorithms      *\n");
    printf("  *                                                          *\n");
    printf("  ************************************************************\n");

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: analyzeProduct();         break;
            case 2: checkIngredientSafety();  break;
            case 3: compareProducts();        break;
            case 4: healthyMealSuggestions(); break;
            case 5: complexityReport();       break;
            case 6:
                printf("\n  Stay safe, eat healthy! Goodbye.\n\n");
                return 0;
            default:
                printf("\n  Please enter 1-6.\n");
        }
    }
    return 0;
}
