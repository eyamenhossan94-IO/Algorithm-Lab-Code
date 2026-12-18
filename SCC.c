/*
   Part 4: Strongly Connected Components (Kosaraju)
   (directed graphs only)

   Step 1: DFS on the graph, save the finishing order
   Step 2: make the transpose graph (reverse every edge)
   Step 3: DFS on the transpose, last finished vertex first
   Step 4: every DFS tree in step 3 is one SCC
*/

#include <stdio.h>

#define MAX 100

int adj[MAX][MAX];      // original graph (starts as all 0)
int rev[MAX][MAX];      // transpose graph (starts as all 0)
int n, m;               // n = vertices, m = edges

int seen[MAX];          // visited or not
int fin[MAX];           // finish time from the first DFS
int order[MAX];         // vertices in the order they finished
int orderCnt = 0;
int t = 0;              // time counter

int comp[MAX];          // component number of each vertex
int compCnt = 0;


// DFS on the original graph
void dfs1(int u)
{
    int v;

    seen[u] = 1;

    for (v = 1; v <= n; v++)
        if (adj[u][v] == 1 && seen[v] == 0)
            dfs1(v);

    // u is finished now
    t++;
    fin[u] = t;
    order[orderCnt++] = u;
}


// DFS on the transpose graph, marks everything it reaches with c
void dfs2(int u, int c)
{
    int v;

    seen[u] = 1;
    comp[u] = c;

    for (v = 1; v <= n; v++)
        if (rev[u][v] == 1 && seen[v] == 0)
            dfs2(v, c);
}


int main()
{
    int i, j, c, first;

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
        int a, b;
        printf("Edge %d: ", i);
        if (scanf("%d %d", &a, &b) != 2 || a < 1 || a > n || b < 1 || b > n)
        {
            printf("Invalid edge endpoints.\n");
            return 1;
        }
        adj[a][b] = 1;
    }

    // ----- Step 1: DFS on the original graph -----
    for (i = 1; i <= n; i++)
        if (seen[i] == 0)
            dfs1(i);

    printf("\nStep 1: DFS on the original graph\n");
    printf("\nVertex   Finish Time\n");

    for (i = 1; i <= n; i++)
        printf("  %2d        %3d\n", i, fin[i]);

    // ----- Step 2: make the transpose graph -----
    for (i = 1; i <= n; i++)
        for (j = 1; j <= n; j++)
            if (adj[i][j] == 1)
                rev[j][i] = 1;      // flip the edge

    printf("\nStep 2: Transpose graph (all edges reversed)\n\n");

    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
            printf("%d ", rev[i][j]);
        printf("\n");
    }

    // ----- Step 3: DFS on the transpose, last finished first -----
    for (i = 1; i <= n; i++)
        seen[i] = 0;

    for (i = orderCnt - 1; i >= 0; i--)
    {
        if (seen[order[i]] == 0)
        {
            compCnt++;
            dfs2(order[i], compCnt);
        }
    }

    // ----- Step 4: print the components -----
    printf("\nStep 3 and 4: Strongly Connected Components\n\n");

    for (c = 1; c <= compCnt; c++)
    {
        printf("  SCC %d: { ", c);
        first = 1;

        for (i = 1; i <= n; i++)
        {
            if (comp[i] == c)
            {
                if (first == 0)
                    printf(", ");

                printf("%d", i);
                first = 0;
            }
        }

        printf(" }\n");
    }

    printf("\nTotal SCCs: %d\n", compCnt);

    if (compCnt == 1)
        printf("The graph is strongly connected.\n");
    else
        printf("The graph is not strongly connected.\n");

    return 0;
}
