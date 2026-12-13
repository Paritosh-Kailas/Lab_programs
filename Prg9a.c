#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int vertices;
    int start;
    int *matrix;
    int *visited;
    int *queue;
    int front = 0;
    int rear = 0;

    printf("Enter the number of vertices: ");
    if (scanf("%d", &vertices) != 1 || vertices <= 0) {
        fprintf(stderr, "The number of vertices must be positive.\n");
        return 1;
    }

    matrix = malloc((size_t)vertices * (size_t)vertices * sizeof(*matrix));
    visited = calloc((size_t)vertices, sizeof(*visited));
    queue = malloc((size_t)vertices * sizeof(*queue));
    if (matrix == NULL || visited == NULL || queue == NULL) {
        fprintf(stderr, "Unable to allocate memory.\n");
        free(matrix);
        free(visited);
        free(queue);
        return 1;
    }

    printf("Enter the adjacency matrix (%d x %d):\n", vertices, vertices);
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (scanf("%d", &matrix[i * vertices + j]) != 1) {
                fprintf(stderr, "Invalid adjacency matrix.\n");
                free(matrix);
                free(visited);
                free(queue);
                return 1;
            }
        }
    }

    printf("Enter the starting vertex (0 to %d): ", vertices - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= vertices) {
        fprintf(stderr, "The starting vertex is out of range.\n");
        free(matrix);
        free(visited);
        free(queue);
        return 1;
    }

    visited[start] = 1;
    queue[rear++] = start;
    printf("BFS traversal order: ");

    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (int neighbor = 0; neighbor < vertices; neighbor++) {
            if (matrix[current * vertices + neighbor] != 0 &&
                !visited[neighbor]) {
                visited[neighbor] = 1;
                queue[rear++] = neighbor;
            }
        }
    }
    printf("\n");

    free(matrix);
    free(visited);
    free(queue);
    return 0;
}
