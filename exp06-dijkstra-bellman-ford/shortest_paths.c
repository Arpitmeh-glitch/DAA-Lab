#include <stdio.h>
#include <limits.h>
#include <time.h>
#define MAX 100
#define infini INT_MAX
typedef struct {
int src;
int destin;
int w;
} edge;
void dijkstra(int g[MAX][MAX], int V, int src, int dist[]) {
int visited[MAX] = {0};
for (int i = 0; i < V; i++)
dist[i] = infini;
dist[src] = 0;
for (int count = 0; count < V - 1; count++) {
int min = infini;
int u = -1;
for (int v = 0; v < V; v++) {
if (!visited[v] && dist[v] < min) {
min = dist[v];
u = v;
}
}
if (u == -1)
break;
visited[u] = 1;
for (int v = 0; v < V; v++) {
if (!visited[v] &&
g[u][v] != 0 &&
dist[u] != infini &&
dist[u] + g[u][v] < dist[v]) {
dist[v] = dist[u] + g[u][v];
}
}
}
}
int bellmanFord(edge edges[], int V, int E,
int src, int dist[]) {
for (int i = 0; i < V; i++)
dist[i] = infini;
dist[src] = 0;
for (int i = 1; i <= V - 1; i++) {
for (int j = 0; j < E; j++) {
int u = edges[j].src;
int v = edges[j].destin;
int w = edges[j].w;
if (dist[u] != infini &&
dist[u] + w < dist[v]) {
dist[v] = dist[u] + w;
}
}
}
for (int j = 0; j < E; j++) {
int u = edges[j].src;
int v = edges[j].destin;
int w = edges[j].w;
if (dist[u] != infini &&
dist[u] + w < dist[v]) {
return 0;
}
}
return 1;
}
int main() {
int V = 5;
int source = 0;
int g[MAX][MAX] = {
{0, 4, 2, 0, 0},
{0, 0, 1, 5, 0},
{0, 0, 0, 8, 10},
{0, 0, 0, 0, 2},
{0, 0, 0, 0, 0}
};
edge edges[MAX * MAX];
int E = 0;
for (int i = 0; i < V; i++) {
for (int j = 0; j < V; j++) {
if (g[i][j] != 0) {
edges[E].src = i;
edges[E].destin = j;
edges[E].w = g[i][j];
E++;
}
}
}
int dijdist[MAX];
int belldist[MAX];
clock_t start, end;
double dijtime, belltime;
start = clock();
dijkstra(g, V, source, dijdist);
end = clock();
dijtime =
((double)(end - start)) / CLOCKS_PER_SEC;
start = clock();
int result =
bellmanFord(edges, V, E, source, belldist);
end = clock();
belltime =
((double)(end - start)) / CLOCKS_PER_SEC;
printf("Dijkstra Shortest Distances:\n");
for (int i = 0; i < V; i++)
printf("0 -> %d = %d\n", i, dijdist[i]);
printf("\nBellman-Ford Shortest Distances:\n");
if (result) {
for (int i = 0; i < V; i++)
printf("0 -> %d = %d\n", i, belldist[i]);
} else {
printf("Negative weight cycle detected.\n");
}
printf("\nDijkstra Execution Time: %f seconds\n",
dijtime);
printf("Bellman-Ford Execution Time: %f seconds\n",
belltime);
return 0;
}
