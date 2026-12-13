/* Lab 9:
   A. Traverse a graph using Breadth-First Search (BFS)
   B. Check whether a given graph is connected or not using Depth-First Search (DFS)
   The graph is stored as an adjacency matrix (vertices numbered 0 to n-1) */
#include <stdio.h>
#define MAX 20

int adj[MAX][MAX], visited[MAX], n;

void readGraph()
{
    int i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter the adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);
}

/* ---------- A. BFS ---------- */
void bfs(int start)
{
    int queue[MAX], front = 0, rear = -1, i, v;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    visited[start] = 1;
    queue[++rear] = start;
    printf("BFS traversal starting from vertex %d: ", start);
    while (front <= rear)
    {
        v = queue[front++];
        printf("%d ", v);
        for (i = 0; i < n; i++)
            if (adj[v][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                queue[++rear] = i;
            }
    }
    printf("\n");
}

/* ---------- B. DFS connectivity ---------- */
void dfs(int v)
{
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++)
        if (adj[v][i] == 1 && !visited[i])
            dfs(i);
}

void checkConnected()
{
    int i, connected = 1;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    printf("DFS traversal from vertex 0: ");
    dfs(0);
    printf("\n");
    for (i = 0; i < n; i++)
        if (!visited[i])
        {
            connected = 0;
            printf("Vertex %d is not reachable\n", i);
        }
    if (connected)
        printf("The graph is CONNECTED\n");
    else
        printf("The graph is NOT CONNECTED\n");
}

int main()
{
    int choice, start;
    while (1)
    {
        printf("\n===== LAB 9 =====\n");
        printf("1.BFS Traversal  2.Check Connectivity using DFS  3.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            readGraph();
            printf("Enter starting vertex: ");
            scanf("%d", &start);
            bfs(start);
            break;
        case 2:
            readGraph();
            checkConnected();
            break;
        case 3:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
