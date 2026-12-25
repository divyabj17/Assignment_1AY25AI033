
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct Node {
    int vertex;
    struct Node *next;
};

struct Node *adj[MAX];
int visited[MAX];
int dfn[MAX], low[MAX], parent[MAX];
int timer = 0;
int articulation[MAX];
int n;

void addEdge(int u, int v) {
    struct Node *p = malloc(sizeof(struct Node));
    p->vertex = v;
    p->next = adj[u];
    adj[u] = p;

    p = malloc(sizeof(struct Node));
    p->vertex = u;
    p->next = adj[v];
    adj[v] = p;
}

void resetVisited() {
    int i;
    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }
}
   

void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);

    struct Node *p = adj[v];

    while (p != NULL) {
        int w = p->vertex;

        if (!visited[w])
            dfs(w);

        p = p->next;
    }
}

void bfs(int start) {
    int queue[MAX], front = 0, rear = 0;

    resetVisited();

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        struct Node *p = adj[v];

        while (p != NULL) {
            int w = p->vertex;

            if (!visited[w]) {
                visited[w] = 1;
                queue[rear++] = w;
            }

            p = p->next;
        }
    }
}

void connectedComponents() {
    int count = 0;

    resetVisited();

    printf("\nConnected Components:\n");
    
    int i;
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            printf("Component %d: ", count);
            dfs(i);
            printf("\n");
        }
    }

    printf("Total components = %d\n", count);
}

int dfsTree(int v, int *edges) {
    visited[v] = 1;

    struct Node *p = adj[v];

    while (p != NULL) {
        int w = p->vertex;

        if (!visited[w]) {
            printf("%d - %d\n", v, w);
            (*edges)++;
            dfsTree(w, edges);
        }

        p = p->next;
    }

    return 0;
}

void dfsSpanningTree(int start) {
    int edges = 0;

    resetVisited();

    printf("\nDFS Spanning Tree Edges:\n");
    dfsTree(start, &edges);

    printf("Number of DFS tree edges = %d\n", edges);
    printf("Expected edges for connected graph = %d\n", n - 1);
}

void bfsSpanningTree(int start) {
    int queue[MAX], front = 0, rear = 0;
    int edges = 0;

    resetVisited();

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Spanning Tree Edges:\n");

    while (front < rear) {
        int v = queue[front++];

        struct Node *p = adj[v];

        while (p != NULL) {
            int w = p->vertex;

            if (!visited[w]) {
                visited[w] = 1;
                queue[rear++] = w;

                printf("%d - %d\n", v, w);
                edges++;
            }

            p = p->next;
        }
    }

    printf("Number of BFS tree edges = %d\n", edges);
    printf("Expected edges for connected graph = %d\n", n - 1);
}

void articulationDFS(int u) {
    int children = 0;

    visited[u] = 1;
    dfn[u] = low[u] = ++timer;

    struct Node *p = adj[u];

    while (p != NULL) {
        int v = p->vertex;

        if (!visited[v]) {
            children++;
            parent[v] = u;

            articulationDFS(v);

            if (low[v] < low[u])
                low[u] = low[v];

            if (parent[u] == -1 && children > 1)
                articulation[u] = 1;

            if (parent[u] != -1 && low[v] >= dfn[u])
                articulation[u] = 1;
        }
        else if (v != parent[u]) {
            if (dfn[v] < low[u])
                low[u] = dfn[v];
        }

        p = p->next;
    }
}

void findArticulationPoints() {
    resetVisited();
    int i;

    for ( i = 0; i < n; i++) {
        dfn[i] = 0;
        low[i] = 0;
        parent[i] = -1;
        articulation[i] = 0;
    }

    timer = 0;
    
	
    for ( i = 0; i < n; i++) {
        if (!visited[i])
            articulationDFS(i);
    }

    printf("\nVertex\tDFN\tLOW\n");

    for ( i = 0; i < n; i++)
        printf("%d\t%d\t%d\n", i, dfn[i], low[i]);

    printf("Articulation Points: ");

    for ( i = 0; i < n; i++) {
        if (articulation[i])
            printf("%d ", i);
    }

    printf("\n");
}

void clearGraph() {
	int i;
    for ( i = 0; i < n; i++) {
        struct Node *p = adj[i];

        while (p != NULL) {
            struct Node *temp = p;
            p = p->next;
            free(temp);
        }

        adj[i] = NULL;
    }
}

int main() {
	int i;
    int edges1[][2] = {
        {0, 1}, {0, 2}, {1, 3},
        {2, 3}, {3, 4}, {4, 5}
    };

    n = 6;

    for ( i = 0; i < n; i++)
        adj[i] = NULL;

    for ( i = 0; i < 6; i++)
        addEdge(edges1[i][0], edges1[i][1]);

    printf("Q5 GRAPH\n");

    resetVisited();
    printf("DFS: ");
    dfs(0);

    printf("\nBFS: ");
    bfs(0);

    connectedComponents();
    dfsSpanningTree(0);
    bfsSpanningTree(0);
    findArticulationPoints();

    clearGraph();

    n = 8;

    for ( i = 0; i < n; i++)
        adj[i] = NULL;

    int edges2[][2] = {
        {0, 1}, {0, 2}, {1, 3},
        {2, 3}, {4, 5}, {5, 6}, {6, 7}
    };

    for (i = 0; i < 7; i++)
        addEdge(edges2[i][0], edges2[i][1]);

    printf("\nSECOND GRAPH\n");
    connectedComponents();

    clearGraph();

    return 0;
}

