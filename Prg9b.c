#include <stdio.h>
#include <stdlib.h>

static void dfs(int vertex, int vertices, const int *matrix, int *visited)
{
    visited[vertex] = 1;

    for (int neighbor = 0; neighbor < vertices; neighbor++) {
        if (matrix[vertex * vertices + neighbor] != 0 && !visited[neighbor]) {
            dfs(neighbor, vertices, matrix, visited);
        }
    }
}

int main(void)
{
    int vertices;
    int *matrix;
    int *visited;
    int connected = 1;

    printf("Enter the number of vertices: ");
    if (scanf("%d", &vertices) != 1 || vertices <= 0) {
        fprintf(stderr, "The number of vertices must be positive.\n");
        return 1;
    }

    matrix = malloc((size_t)vertices * (size_t)vertices * sizeof(*matrix));
    visited = calloc((size_t)vertices, sizeof(*visited));
    if (matrix == NULL || visited == NULL) {
        fprintf(stderr, "Unable to allocate memory.\n");
        free(matrix);
        free(visited);
        return 1;
    }

    printf("Enter the adjacency matrix (%d x %d):\n", vertices, vertices);
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (scanf("%d", &matrix[i * vertices + j]) != 1) {
                fprintf(stderr, "Invalid adjacency matrix.\n");
                free(matrix);
                free(visited);
                return 1;
            }
        }
    }

    dfs(0, vertices, matrix, visited);
    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            connected = 0;
            break;
        }
    }

    if (connected) {
        printf("The graph is connected.\n");
    } else {
        printf("The graph is not connected.\n");
    }

    free(matrix);
    free(visited);
    return 0;
}
