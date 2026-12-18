/*
   Part 2: Depth First Search (DFS)
   - Take a graph (directed or undirected)
   - Show the adjacency matrix
   - DFS traversal
   - DFS path from one vertex to another
*/

#include <stdio.h>

#define MAX 100

int adj[MAX][MAX];      // adjacency matrix (starts as all 0)
int n, m;               // n = vertices, m = edges
int seen[MAX];          // visited or not
int parent[MAX];        // who found this vertex (used for the path)


// DFS traversal, just prints the vertices as we visit them
void dfs(int u)
{
    int v;

    seen[u] = 1;
    printf("%d ", u);

    for (v = 1; v <= n; v++)
        if (adj[u][v] == 1 && seen[v] == 0)
            dfs(v);             // go deeper first
}


// DFS that stops when it reaches the destination
// returns 1 if found, 0 if not
int findPath(int u, int dest)
{
    int v;

    seen[u] = 1;

    if (u == dest)
        return 1;

    for (v = 1; v <= n; v++)
    {
        if (adj[u][v] == 1 && seen[v] == 0)
        {
            parent[v] = u;

            if (findPath(v, dest) == 1)
                return 1;
        }
    }

    return 0;       // nothing found from here
}


// prints the path by going back through parents
void printPath(int u)
{
    if (parent[u] != -1)
        printPath(parent[u]);

    printf("%d ", u);
}


int main()
{
    int i, j, a, b;
    int type, start, dest;

    printf("1. Directed Graph\n2. Undirected Graph\nChoose: ");
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2))
    {
        printf("Invalid graph type.\n");
        return 1;
    }

    // ----- take the graph from the user -----
    printf("Enter number of vertices (1-%d): ", MAX - 1);
    if (scanf("%d", &n) != 1 || n < 1 || n >= MAX)
    {
        printf("Invalid vertex count.\n");
        return 1;
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &m) != 1 || m < 0)
    {
        printf("Invalid edge count.\n");
        return 1;
    }

    printf("Enter the edges (vertex numbers 1 to %d):\n", n);

    for (i = 1; i <= m; i++)
    {
        printf("Edge %d: ", i);
        if (scanf("%d %d", &a, &b) != 2 || a < 1 || a > n || b < 1 || b > n)
        {
            printf("Invalid edge endpoints.\n");
            return 1;
        }

        adj[a][b] = 1;

        // undirected means both sides
        if (type == 2)
            adj[b][a] = 1;
    }

    // ----- show the adjacency matrix -----
    printf("\nAdjacency Matrix:\n\n");

    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }

    // ----- DFS traversal -----
    printf("\nEnter starting vertex (1-%d): ", n);
    if (scanf("%d", &start) != 1 || start < 1 || start > n)
    {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    printf("\nDFS Traversal: ");
    dfs(start);
    printf("\n");

    // ----- DFS path -----
    printf("\nFor path -> enter starting vertex: ");
    if (scanf("%d", &start) != 1 || start < 1 || start > n)
    {
        printf("Invalid starting vertex.\n");
        return 1;
    }
    printf("Enter destination vertex: ");
    if (scanf("%d", &dest) != 1 || dest < 1 || dest > n)
    {
        printf("Invalid destination vertex.\n");
        return 1;
    }

    // reset before the second search
    for (i = 1; i <= n; i++)
    {
        seen[i] = 0;
        parent[i] = -1;
    }

    if (findPath(start, dest) == 0)
    {
        printf("\nNo path exists.\n");
        return 0;
    }

    printf("\nDFS Path: ");
    printPath(dest);
    printf("\n");

    return 0;
}
