#include <stdio.h>
#include <string.h>

#define MAX 20

char cities[MAX][20];
int adj[MAX][MAX];
int n; // number of cities

// a. Create the graph: read city names, then roads (as pairs of city numbers)
void createGraph() {
    int edges, u, v;
    printf("Enter number of cities: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter name of city %d: ", i + 1);
        scanf("%s", cities[i]);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adj[i][j] = 0;

    printf("Enter number of roads: ");
    scanf("%d", &edges);
    printf("Enter each road as two city numbers (1 to %d):\n", n);
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        adj[u - 1][v - 1] = 1;

        adj[v - 1][u - 1] = 1; // roads are two-way
    }
    printf("Graph created.\n");
}

// b. Display the graph as an adjacency matrix with city names
void display() {
    printf("\nAdjacency Matrix:\n%-10s", "");
    for (int i = 0; i < n; i++) printf("%-10s", cities[i]);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%-10s", cities[i]);
        for (int j = 0; j < n; j++)
            printf("%-10d", adj[i][j]);
        printf("\n");
    }
}

// BFS from a given city index; marks visited[] and returns nothing (used by both c and d)
void bfs(int start, int visited[]) {
    int queue[MAX], front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int u = queue[front++];
        for (int v = 0; v < n; v++) {
            if (adj[u][v] == 1 && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
}

// c. Print all cities reachable from a given city
void reachableCities() {
    char name[20];
    int visited[MAX] = {0};
    printf("Enter city name: ");
    scanf("%s", name);

    int start = -1;
    for (int i = 0; i < n; i++)
        if (strcmp(cities[i], name) == 0) start = i;

    if (start == -1) {
        printf("City not found.\n");
        return;
    }
    bfs(start, visited);
    printf("Cities reachable from %s:\n", name);
    for (int i = 0; i < n; i++)
        if (visited[i] && i != start)
            printf("%s\n", cities[i]);
}

// d. Check whether two given cities are connected via road

void checkConnectivity() {
    char name1[20], name2[20];
    int visited[MAX] = {0};
    printf("Enter first city name: ");
    scanf("%s", name1);
    printf("Enter second city name: ");
    scanf("%s", name2);

    int u = -1, v = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(cities[i], name1) == 0) u = i;
        if (strcmp(cities[i], name2) == 0) v = i;
    }
    if (u == -1 || v == -1) {
        printf("One or both cities not found.\n");
        return;
    }
    bfs(u, visited);
    if (visited[v])
        printf("%s and %s are connected.\n", name1, name2);
    else
        printf("%s and %s are NOT connected.\n", name1, name2);
}

int main() {
    int choice;
    do {
        printf("\n----- CITY CONNECTIVITY MENU -----\n");
        printf("1. Create Graph\n");
        printf("2. Display Graph\n");
        printf("3. Print Reachable Cities from a Given City\n");
        printf("4. Check Connectivity Between Two Cities\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createGraph(); break;
            case 2: display(); break;
            case 3: reachableCities(); break;
            case 4: checkConnectivity(); break;
            case 5: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
