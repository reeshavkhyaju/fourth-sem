/* lab9_qn1.cpp - Graph traversals: BFS (using a queue) and DFS (recursive)
	on an adjacency matrix representation of an undirected graph. */
#include <stdio.h>
#define SIZE 10
int adj[SIZE][SIZE], visited[SIZE];
int queue[SIZE], front = -1, rear = -1;
void enqueue(int value) {
	if (rear == SIZE - 1)
		return;
	if (front == -1) front = 0;
	queue[++rear] = value;
}
int dequeue() {
	if (front == -1 || front > rear)
		return -1;
	return queue[front++];
}
// BFS function
void bfs(int start, int n) {
	for (int i = 0; i < n; i++) visited[i] = 0;
	enqueue(start);
	visited[start] = 1;
	printf("BFS Traversal: ");
	while (front <= rear) {
		int node = dequeue();
		printf("%d ", node);
		for (int i = 0; i < n; i++) {
				if (adj[node][i] && !visited[i]) {
				enqueue(i);
				visited[i] = 1;
				}
			}
		}
	printf("\n");
}
// DFS function (recursive)
void dfs(int node, int n) {
	visited[node] = 1;
	printf("%d ", node);
	for (int i = 0; i < n; i++) {
		if (adj[node][i] && !visited[i])
			dfs(i, n);
	}
}

int main() {
	int n, edges, u, v, start;
	printf("Enter number of vertices: ");
	scanf("%d", &n);
	printf("Enter number of edges: ");
	scanf("%d", &edges);
	
	// Initializing adjacency matrix
	for (int i = 0; i < edges; i++) {
		printf("Enter edge (u v): ");
		scanf("%d%d", &u, &v);
		adj[u][v] = adj[v][u] = 1;
	}
	printf("Enter starting vertex for BFS & DFS: ");
	scanf("%d", &start);
	
	bfs(start, n);
	
	for (int i = 0; i < n; i++) visited[i] = 0;
	
	printf("DFS Traversal: ");
	dfs(start, n);
	printf("\n");
	return 0;
	}
