
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct node
{
    int vertex;
    struct node *next;
};

int matrix[MAX][MAX];
struct node *list[MAX];

int n, e, directed;

void InsertEdge(int u, int v)
{
    struct node *p;

    if (matrix[u][v] == 1)
        return;

    matrix[u][v] = 1;

    p = (struct node *)malloc(sizeof(struct node));
    p->vertex = v;
    p->next = list[u];
    list[u] = p;

    if (!directed)
    {
        matrix[v][u] = 1;

        p = (struct node *)malloc(sizeof(struct node));
        p->vertex = u;
        p->next = list[v];
        list[v] = p;
    }
}

void DeleteEdge(int u, int v)
{
    struct node *p, *prev;

    if (matrix[u][v] == 0)
        return;

    matrix[u][v] = 0;

    prev = NULL;
    p = list[u];

    while (p != NULL)
    {
        if (p->vertex == v)
        {
            if (prev == NULL)
                list[u] = p->next;
            else
                prev->next = p->next;

            free(p);
            break;
        }

        prev = p;
        p = p->next;
    }

    if (!directed)
    {
        matrix[v][u] = 0;

        prev = NULL;
        p = list[v];

        while (p != NULL)
        {
            if (p->vertex == u)
            {
                if (prev == NULL)
                    list[v] = p->next;
                else
                    prev->next = p->next;

                free(p);
                break;
            }

            prev = p;
            p = p->next;
        }
    }
}

void Adjacent(int v)
{
    int i;

    printf("Vertices adjacent to %d: ", v);

    for (i = 0; i < n; i++)
    {
        if (matrix[v][i] == 1)
            printf("%d ", i);
    }

    printf("\n");
}

int IsEmpty()
{
    int i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (matrix[i][j] == 1)
                return 0;

    return 1;
}

void displayMatrix()
{
    int i, j;

    printf("\nAdjacency Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", matrix[i][j]);

        printf("\n");
    }
}

void displayList()
{
    int i;
    struct node *p;

    printf("\nAdjacency List:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d -> ", i);

        p = list[i];

        while (p != NULL)
        {
            printf("%d -> ", p->vertex);
            p = p->next;
        }

        printf("NULL\n");
    }
}

void calculateDegrees()
{
    int i, j;
    int degree, indegree, outdegree;
    int sum = 0;

    if (!directed)
    {
        printf("\nVertex Degrees:\n");

        for (i = 0; i < n; i++)
        {
            degree = 0;

            for (j = 0; j < n; j++)
                degree += matrix[i][j];

            printf("Degree of %d = %d\n", i, degree);
            sum += degree;
        }

        printf("\nSum of degrees = %d\n", sum);

        printf("Edges = %d\n", e);

        if (sum == 2 * e)
            printf("Verification: Satisfied\n");
        else
            printf("Verification: Not satisfied\n");
    }
    else
    {
        printf("\nIn-degree and Out-degree:\n");

        for (i = 0; i < n; i++)
        {
            indegree = 0;
            outdegree = 0;

            for (j = 0; j < n; j++)
            {
                outdegree += matrix[i][j];
                indegree += matrix[j][i];
            }

            printf("Vertex %d: In-degree = %d, Out-degree = %d\n",
                   i, indegree, outdegree);
        }

        printf("\nSum of in-degrees = %d\n", e);
        printf("Sum of out-degrees = %d\n", e);
    }
}

void memoryUsage()
{
    int matrixMemory;
    int listNodes;
    int listMemory;

    matrixMemory = n * n;

    if (directed)
        listNodes = e;
    else
        listNodes = 2 * e;

    listMemory = n + listNodes;

    printf("\nMemory Usage:\n");
    printf("Adjacency Matrix = %d cells\n", matrixMemory);
    printf("Adjacency List = %d cells\n", listMemory);

    if (e < n * (n - 1) / 2)
        printf("Adjacency List is suitable for sparse graphs.\n");
    else
        printf("Adjacency Matrix may be suitable for dense graphs.\n");
}

void initialize()
{
    int i, j;

    for (i = 0; i < MAX; i++)
    {
        list[i] = NULL;

        for (j = 0; j < MAX; j++)
            matrix[i][j] = 0;
    }
}

int main()
{
    int i, u, v;

    initialize();

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter 0 for Undirected or 1 for Directed: ");
    scanf("%d", &directed);

    if (n < 1 || n > MAX || e < 0 || e > n * (n - 1))
    {
        printf("Invalid graph size.\n");
        return 0;
    }

    printf("Enter edges (u v):\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n)
        {
            printf("Invalid vertex. Enter edge again.\n");
            i--;
            continue;
        }

        if (u == v)
        {
            printf("Self-loop not allowed. Enter again.\n");
            i--;
            continue;
        }

        if (matrix[u][v] == 1)
        {
            printf("Duplicate edge not allowed. Enter again.\n");
            i--;
            continue;
        }

        InsertEdge(u, v);
    }

    displayMatrix();
    displayList();

    calculateDegrees();

    printf("\nIs graph empty? %s\n",
           IsEmpty() ? "Yes" : "No");

    printf("\n");
    printf("Enter vertex for Adjacent operation: ");
    scanf("%d", &v);

    if (v >= 0 && v < n)
        Adjacent(v);

    memoryUsage();

    return 0;
}

