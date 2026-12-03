/*
   Part 1: Breadth First Search (BFS)
   - Take a graph (directed or undirected)
   - Show the adjacency matrix
   - BFS traversal
   - BFS path (shortest path by number of edges)
*/

#include <stdio.h>

#define MAX 100

int adj[MAX][MAX];      // adjacency matrix (starts as all 0)
int n, m;               // n = vertices, m = edges
int seen[MAX];          // visited or not
int parent[MAX];        // who found this vertex (used for the path)
int queue[MAX];         // the BFS queue
int front, rear;        // front = next to remove, rear = next free spot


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
    int type, start, dest, u;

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

    // ----- BFS traversal -----
    printf("\nEnter starting vertex: ");
    scanf("%d", &start);

    front = 0;
    rear = 0;

    queue[rear++] = start;      // put the start vertex in the queue
    seen[start] = 1;

    printf("\nBFS Traversal: ");

    while (front < rear)
    {
        u = queue[front++];     // take one vertex out of the queue
        printf("%d ", u);

        // add all new neighbours of u
        for (i = 1; i <= n; i++)
        {
            if (adj[u][i] == 1 && seen[i] == 0)
            {
                seen[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    printf("\n");

    // ----- BFS path -----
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

    front = 0;
    rear = 0;

    queue[rear++] = start;
    seen[start] = 1;

    while (front < rear)
    {
        u = queue[front++];

        // reached the destination, no need to go further
        if (u == dest)
            break;

        for (i = 1; i <= n; i++)
        {
            if (adj[u][i] == 1 && seen[i] == 0)
            {
                seen[i] = 1;
                parent[i] = u;      // remember who found i
                queue[rear++] = i;
            }
        }
    }

    if (seen[dest] == 0)
    {
        printf("\nNo path exists.\n");
        return 0;
    }

    printf("\nBFS Path: ");
    printPath(dest);
    printf("\n");

    return 0;
}
