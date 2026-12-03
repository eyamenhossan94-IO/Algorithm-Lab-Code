/*
   Part 3: DFS edge classification + cycle check
   - Finds Tree, Back, Forward and Cross edges
   - Prints discovery and finish time of every vertex
   - Checks for a cycle and prints it
*/

#include <stdio.h>

#define MAX 100

int adj[MAX][MAX];      // adjacency matrix (starts as all 0)
int used[MAX][MAX];     // edge already checked? (starts as all 0)
int n, m;               // n = vertices, m = edges
int kind;               // 1 = directed, 2 = undirected
char *arrow;            // "->" for directed, "-" for undirected

int color[MAX];         // 0 = white, 1 = gray, 2 = black
int start_t[MAX];       // discovery time
int end_t[MAX];         // finish time
int t = 0;              // time counter
int hasCycle = 0;
int parent[MAX];        // who found this vertex

int backFrom[MAX * MAX];    // saved back edges (from -> to)
int backTo[MAX * MAX];
int backCnt = 0;


void dfs(int u)
{
    int v;

    color[u] = 1;           // gray = working on it
    t++;
    start_t[u] = t;

    for (v = 1; v <= n; v++)
    {
        if (adj[u][v] == 0)
            continue;

        // undirected: we already saw this edge from the other side
        if (kind == 2 && used[u][v] == 1)
            continue;

        used[u][v] = 1;
        if (kind == 2)
            used[v][u] = 1;

        if (color[v] == 0)                  // new vertex
        {
            printf("  %d %s %d : Tree Edge\n", u, arrow, v);
            parent[v] = u;
            dfs(v);
        }
        else if (color[v] == 1)             // still open
        {
            printf("  %d %s %d : Back Edge\n", u, arrow, v);
            hasCycle = 1;
            backFrom[backCnt] = u;          // save for the cycle path
            backTo[backCnt] = v;
            backCnt++;
        }
        else if (start_t[u] < start_t[v])   // already finished
            printf("  %d %s %d : Forward Edge\n", u, arrow, v);
        else
            printf("  %d %s %d : Cross Edge\n", u, arrow, v);
    }

    color[u] = 2;           // black = done
    t++;
    end_t[u] = t;
}


// prints the path from v down to u by going through parents
void printPath(int u, int v)
{
    if (u != v)
        printPath(parent[u], v);

    printf("%d %s ", u, arrow);
}


int main()
{
    int i, a, b, s;

    printf("1. Directed Graph\n2. Undirected Graph\nChoose: ");
    scanf("%d", &kind);
    arrow = (kind == 1) ? "->" : "-";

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
        if (kind == 2)
            adj[b][a] = 1;
    }

    printf("\nEnter starting vertex: ");
    scanf("%d", &s);

    for (i = 1; i <= n; i++)
        parent[i] = -1;

    printf("\nDFS Edge Classification:\n");

    dfs(s);

    // some vertices may not be reached from s
    for (i = 1; i <= n; i++)
        if (color[i] == 0)
            dfs(i);

    printf("\nVertex   Discovery   Finish\n");

    for (i = 1; i <= n; i++)
        printf("  %2d        %3d       %3d\n", i, start_t[i], end_t[i]);

    printf("\nCycle Check: ");

    if (hasCycle == 1)
    {
        printf("Cycle detected.\n");
        printf("\nCycle Path:\n");

        for (i = 0; i < backCnt; i++)
        {
            printf("  ");
            printPath(backFrom[i], backTo[i]);
            printf("%d\n", backTo[i]);
        }
    }
    else
    {
        printf("Cycle does not exist.\n");
    }

    return 0;
}
