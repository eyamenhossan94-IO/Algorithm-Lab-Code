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
    scanf("%d", &type);

    // ----- take the graph from the user -----
    printf("Enter number of vertices (1-99): ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter the edges (vertex numbers 1 to %d):\n", n);

    for (i = 1; i <= m; i++)
    {
        printf("Edge %d: ", i);
        scanf("%d %d", &a, &b);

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
    printf("\nEnter starting vertex: ");
    scanf("%d", &start);

    printf("\nDFS Traversal: ");
    dfs(start);
    printf("\n");

    // ----- DFS path -----
    printf("\nFor path -> enter starting vertex: ");
    scanf("%d", &start);
    printf("Enter destination vertex: ");
    scanf("%d", &dest);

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
