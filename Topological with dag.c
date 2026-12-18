/*
   Part 5: DAG check and topological sort
   (directed graphs only)

   - DFS finds cycles (we reach a gray vertex again)
   - No cycle means the graph is a DAG
   - Reverse of the finishing order = topological order
*/

#include <stdio.h>

#define MAX 100

int adj[MAX][MAX];      // adjacency matrix (starts as all 0)
int n, m;               // n = vertices, m = edges

int color[MAX];         // 0 = white, 1 = gray, 2 = black
int order[MAX];         // vertices in the order they finished
int cnt = 0;            // how many are in order[]
int hasCycle = 0;


// DFS that also looks for a cycle
void dfs(int u)
{
    int v;

    color[u] = 1;       // gray = working on it

    for (v = 1; v <= n; v++)
    {
        if (adj[u][v] == 0)
            continue;

        if (color[v] == 1)          // v is still open -> back edge -> cycle
            hasCycle = 1;
        else if (color[v] == 0)     // v is new, go inside
            dfs(v);
    }

    color[u] = 2;       // black = done
    order[cnt++] = u;   // add to the finish list
}


int main()
{
    int i, a, b;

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

    printf("Enter the edges as: from to (vertex numbers 1 to %d)\n", n);

    for (i = 1; i <= m; i++)
    {
        printf("Edge %d: ", i);
        if (scanf("%d %d", &a, &b) != 2 || a < 1 || a > n || b < 1 || b > n)
        {
            printf("Invalid edge endpoints.\n");
            return 1;
        }
        adj[a][b] = 1;
    }

    // ----- run DFS from every vertex that is not visited yet -----
    for (i = 1; i <= n; i++)
        if (color[i] == 0)
            dfs(i);

    // ----- DAG check -----
    printf("\nDAG Check: ");

    if (hasCycle == 1)
        printf("The graph has a cycle, so it is NOT a DAG.\n");
    else
        printf("The graph is a DAG (directed graph with no cycle).\n");

    // ----- topological sort -----
    if (hasCycle == 1)
    {
        printf("\nTopological sort is not possible (graph has a cycle).\n");
        return 0;
    }

    // finish order is backwards, so print it from the end
    printf("\nTopological Order: ");

    for (i = cnt - 1; i >= 0; i--)
    {
        printf("%d", order[i]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\n");

    return 0;
}
