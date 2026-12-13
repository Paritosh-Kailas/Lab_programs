#include <stdio.h>
#include <stdlib.h>

static void display_linear(const int queue[], int front, int rear)
{
    if (front < 0 || front > rear) {
        printf("(empty)\n");
        return;
    }
    for (int i = front; i <= rear; i++) {
        printf("%d", queue[i]);
        if (i < rear) {
            printf(" ");
        }
    }
    printf("\n");
}

static void display_circular(const int queue[], int front, int rear, int size)
{
    int index;

    if (front == -1) {
        printf("(empty)\n");
        return;
    }
    index = front;
    for (;;) {
        printf("%d", queue[index]);
        if (index == rear) {
            break;
        }
        printf(" ");
        index = (index + 1) % size;
    }
    printf("\n");
}

int main(void)
{
    int capacity;
    int *linear_queue;
    int *circular_queue;
    int linear_front = 0;
    int linear_rear = -1;
    int circular_front = -1;
    int circular_rear = -1;
    int choice = -1;
    int input_error = 0;

    printf("Enter the capacity for each queue: ");
    if (scanf("%d", &capacity) != 1 || capacity <= 0) {
        fprintf(stderr, "Queue capacity must be positive.\n");
        return 1;
    }

    linear_queue = malloc((size_t)capacity * sizeof(*linear_queue));
    circular_queue = malloc((size_t)capacity * sizeof(*circular_queue));
    if (linear_queue == NULL || circular_queue == NULL) {
        fprintf(stderr, "Unable to allocate memory for the queues.\n");
        free(linear_queue);
        free(circular_queue);
        return 1;
    }

    while (choice != 0 && !input_error) {
        int value;

        printf("\n1. Enqueue into linear queue\n");
        printf("2. Dequeue from linear queue\n");
        printf("3. Display linear queue\n");
        printf("4. Enqueue into circular queue\n");
        printf("5. Dequeue from circular queue\n");
        printf("6. Display circular queue\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1:
            if (linear_rear == capacity - 1) {
                printf("Linear queue is full.\n");
                break;
            }
            printf("Enter the value to enqueue: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
                break;
            }
            if (linear_rear < 0) {
                linear_front = 0;
            }
            linear_queue[++linear_rear] = value;
            printf("%d enqueued into the linear queue.\n", value);
            break;
        case 2:
            if (linear_rear < 0 || linear_front > linear_rear) {
                printf("Linear queue is empty.\n");
            } else {
                printf("Dequeued from linear queue: %d\n",
                       linear_queue[linear_front++]);
                if (linear_front > linear_rear) {
                    linear_front = 0;
                    linear_rear = -1;
                }
            }
            break;
        case 3:
            printf("Linear queue (front to rear): ");
            display_linear(linear_queue, linear_front, linear_rear);
            break;
        case 4:
            if ((circular_rear + 1) % capacity == circular_front) {
                printf("Circular queue is full.\n");
                break;
            }
            printf("Enter the value to enqueue: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
                break;
            }
            if (circular_front == -1) {
                circular_front = 0;
            }
            circular_rear = (circular_rear + 1) % capacity;
            circular_queue[circular_rear] = value;
            printf("%d enqueued into the circular queue.\n", value);
            break;
        case 5:
            if (circular_front == -1) {
                printf("Circular queue is empty.\n");
            } else {
                printf("Dequeued from circular queue: %d\n",
                       circular_queue[circular_front]);
                if (circular_front == circular_rear) {
                    circular_front = -1;
                    circular_rear = -1;
                } else {
                    circular_front = (circular_front + 1) % capacity;
                }
            }
            break;
        case 6:
            printf("Circular queue (front to rear): ");
            display_circular(circular_queue, circular_front, circular_rear,
                             capacity);
            break;
        case 0:
            break;
        default:
            printf("Choose a listed operation.\n");
            break;
        }
    }

    free(linear_queue);
    free(circular_queue);
    return input_error ? 1 : 0;
}
