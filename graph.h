/*
 * ============================================================
 * GRAPH.H - Graph Algorithms (BFS, DFS, Dijkstra, Prim)
 * Smart Food Inspector - DAA Project
 *
 * Graph: Products -> Ingredients (bipartite)
 * Nodes 0..numProducts-1 = Products
 * Nodes numProducts..numProducts+numIngredients-1 = Ingredients
 * ============================================================
 */
#ifndef GRAPH_H
#define GRAPH_H

#include "data.h"

/* ============================================================
 * BUILD GRAPH: Connect products to their ingredients
 * ============================================================ */
void buildGraph(void) {
    numGraphNodes = numProducts + numIngredients;
    memset(graph, 0, sizeof(graph));

    for (int p = 0; p < numProducts; p++) {
        char lowerList[MAX_INGR_LIST];
        toLowerStr(products[p].ingredients, lowerList);

        for (int ing = 0; ing < numIngredients; ing++) {
            char lowerName[MAX_NAME];
            toLowerStr(ingredients[ing].name, lowerName);
            if (strstr(lowerList, lowerName) != NULL) {
                int w = ingredients[ing].riskScore > 0 ? ingredients[ing].riskScore : 1;
                graph[p][numProducts + ing] = w;
                graph[numProducts + ing][p] = w;
            }
        }
    }
}

/* Get node name */
const char* getNodeName(int node) {
    if (node < numProducts) return products[node].name;
    return ingredients[node - numProducts].name;
}

/* ============================================================
 * DECREASE AND CONQUER: BFS (Breadth-First Search)
 * Find all harmful ingredients connected to a product
 * Time: O(V + E)  Space: O(V)
 * ============================================================ */
void bfsTraversal(void) {
    int startProduct, choice;
    buildGraph();

    printHeader("BFS TRAVERSAL - Find Harmful Ingredients");
    printf("  Available Products:\n");
    for (int i = 0; i < numProducts; i++)
        printf("  %2d. %s\n", i + 1, products[i].name);

    printf("\n  Select product (1-%d): ", numProducts);
    scanf("%d", &choice);
    startProduct = choice - 1;
    if (startProduct < 0 || startProduct >= numProducts) {
        printf("  Invalid choice.\n"); return;
    }

    /* BFS implementation */
    int visited[MAX_GRAPH_NODES] = {0};
    int queue[MAX_GRAPH_NODES], front = 0, rear = 0;

    visited[startProduct] = 1;
    queue[rear++] = startProduct;

    printf("\n  BFS Traversal from \"%s\":\n", products[startProduct].name);
    printf("  Traversal Order: ");

    int harmfulCount = 0;
    char harmfulList[20][MAX_NAME];
    int step = 0;

    while (front < rear) {
        int current = queue[front++];
        printf("%s", getNodeName(current));
        if (front < rear || current != queue[rear - 1]) printf(" -> ");

        /* Check if this is a harmful ingredient */
        if (current >= numProducts) {
            int idx = current - numProducts;
            if (myStricmp(ingredients[idx].type, "Harmful") == 0) {
                strcpy(harmfulList[harmfulCount % 20], ingredients[idx].name);
                harmfulCount++;
            }
        }

        /* Add unvisited neighbors to queue */
        for (int i = 0; i < numGraphNodes; i++) {
            if (graph[current][i] > 0 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
        step++;
    }

    printf("\n\n  Total nodes visited: %d\n", step);
    printf("\n  Harmful Ingredients Found via BFS:\n");
    if (harmfulCount == 0) printf("  None - This product is safe!\n");
    else {
        for (int i = 0; i < harmfulCount; i++)
            printf("  [!] %s\n", harmfulList[i]);
        printf("  Total harmful ingredients: %d\n", harmfulCount);
    }
    printf("\n  Complexity: O(V + E) where V=%d, E=edges\n", numGraphNodes);
}

/* ============================================================
 * DECREASE AND CONQUER: DFS (Depth-First Search)
 * Explore ingredient dependency relationships
 * Time: O(V + E)  Space: O(V)
 * ============================================================ */
int dfsVisited[MAX_GRAPH_NODES];
int dfsOrder[MAX_GRAPH_NODES];
int dfsCount;

void dfsUtil(int node) {
    dfsVisited[node] = 1;
    dfsOrder[dfsCount++] = node;

    for (int i = 0; i < numGraphNodes; i++) {
        if (graph[node][i] > 0 && !dfsVisited[i])
            dfsUtil(i);
    }
}

void dfsTraversal(void) {
    int choice;
    buildGraph();

    printHeader("DFS TRAVERSAL - Explore Ingredient Dependencies");
    printf("  Available Products:\n");
    for (int i = 0; i < numProducts; i++)
        printf("  %2d. %s\n", i + 1, products[i].name);

    printf("\n  Select product (1-%d): ", numProducts);
    scanf("%d", &choice);
    int startProduct = choice - 1;
    if (startProduct < 0 || startProduct >= numProducts) {
        printf("  Invalid choice.\n"); return;
    }

    memset(dfsVisited, 0, sizeof(dfsVisited));
    dfsCount = 0;
    dfsUtil(startProduct);

    printf("\n  DFS Traversal from \"%s\":\n", products[startProduct].name);
    printf("  Exploration Order:\n");
    for (int i = 0; i < dfsCount; i++) {
        int node = dfsOrder[i];
        const char *type = "";
        if (node < numProducts) type = "[PRODUCT]";
        else {
            int idx = node - numProducts;
            type = myStricmp(ingredients[idx].type, "Harmful") == 0 ? "[HARMFUL]" : "[SAFE]";
        }
        printf("  %2d. %-30s %s\n", i + 1, getNodeName(node), type);
    }
    printf("\n  Depth of traversal: %d nodes explored\n", dfsCount);
    printf("  Complexity: O(V + E) where V=%d\n", numGraphNodes);
}

/* ============================================================
 * GREEDY: DIJKSTRA'S ALGORITHM
 * Find safest food path (minimum harmful score)
 * Time: O(V^2)  Space: O(V)
 * ============================================================ */
void dijkstraAlgorithm(void) {
    int choice;
    buildGraph();

    printHeader("DIJKSTRA - Safest Food Path (Minimum Risk)");
    printf("  Available Products:\n");
    for (int i = 0; i < numProducts; i++)
        printf("  %2d. %s\n", i + 1, products[i].name);
    printf("\n  Select source product (1-%d): ", numProducts);
    scanf("%d", &choice);
    int src = choice - 1;
    if (src < 0 || src >= numProducts) { printf("  Invalid.\n"); return; }

    int dist[MAX_GRAPH_NODES], visited[MAX_GRAPH_NODES], parent[MAX_GRAPH_NODES];
    for (int i = 0; i < numGraphNodes; i++) {
        dist[i] = INF; visited[i] = 0; parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < numGraphNodes; count++) {
        /* Find minimum distance unvisited node */
        int u = -1, minDist = INF;
        for (int i = 0; i < numGraphNodes; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i]; u = i;
            }
        }
        if (u == -1) break;
        visited[u] = 1;

        /* Update distances */
        for (int v = 0; v < numGraphNodes; v++) {
            if (graph[u][v] > 0 && !visited[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n  Shortest Risk Distances from \"%s\":\n", products[src].name);
    printf("  %-30s %-10s %-10s\n", "Destination", "Risk Dist", "Type");
    printf("  %-30s %-10s %-10s\n", "------------------------------", "----------", "----------");

    for (int i = 0; i < numGraphNodes; i++) {
        if (dist[i] != INF && i != src) {
            const char *type = (i < numProducts) ? "Product" : 
                (myStricmp(ingredients[i - numProducts].type, "Harmful") == 0 ? "HARMFUL" : "Safe");
            printf("  %-30s %-10d %-10s\n", getNodeName(i), dist[i], type);
        }
    }
    printf("\n  Complexity: O(V^2) = O(%d^2) = O(%d)\n", numGraphNodes, numGraphNodes * numGraphNodes);
}

/* ============================================================
 * GREEDY: PRIM'S MINIMUM SPANNING TREE
 * Build minimum-risk ingredient network
 * Time: O(V^2)  Space: O(V)
 * ============================================================ */
void primMST(void) {
    buildGraph();
    printHeader("PRIM'S MST - Minimum Risk Ingredient Network");

    int key[MAX_GRAPH_NODES], parent[MAX_GRAPH_NODES], inMST[MAX_GRAPH_NODES];
    for (int i = 0; i < numGraphNodes; i++) {
        key[i] = INF; inMST[i] = 0; parent[i] = -1;
    }
    key[0] = 0;

    int totalWeight = 0, edgeCount = 0;

    for (int count = 0; count < numGraphNodes; count++) {
        int u = -1, minKey = INF;
        for (int i = 0; i < numGraphNodes; i++) {
            if (!inMST[i] && key[i] < minKey) {
                minKey = key[i]; u = i;
            }
        }
        if (u == -1) break;
        inMST[u] = 1;

        for (int v = 0; v < numGraphNodes; v++) {
            if (graph[u][v] > 0 && !inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n  Minimum Spanning Tree Edges:\n");
    printf("  %-30s -- %-30s  Weight\n", "Node A", "Node B");
    printf("  %-30s    %-30s  ------\n", "------------------------------", "------------------------------");

    for (int i = 1; i < numGraphNodes; i++) {
        if (parent[i] != -1 && key[i] != INF) {
            printf("  %-30s -- %-30s  %d\n", getNodeName(parent[i]), getNodeName(i), key[i]);
            totalWeight += key[i];
            edgeCount++;
        }
    }
    printf("\n  Total MST Weight (Risk): %d\n", totalWeight);
    printf("  Total Edges: %d\n", edgeCount);
    printf("  Complexity: O(V^2) = O(%d^2)\n", numGraphNodes);
}

#endif /* GRAPH_H */
