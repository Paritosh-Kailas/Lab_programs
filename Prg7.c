#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static int push(Node **top, int value)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }

    node->data = value;
    node->next = *top;
    *top = node;
    return 1;
}

static int pop(Node **top, int *value)
{
    Node *node;

    if (*top == NULL) {
        return 0;
    }

    node = *top;
    *value = node->data;
    *top = node->next;
    free(node);
    return 1;
}

static int enqueue(Node **front, Node **rear, int value)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }

    node->data = value;
    node->next = NULL;
    if (*rear == NULL) {
        *front = node;
    } else {
        (*rear)->next = node;
    }
    *rear = node;
    return 1;
}

static int dequeue(Node **front, Node **rear, int *value)
{
    Node *node;

    if (*front == NULL) {
        return 0;
    }

    node = *front;
    *value = node->data;
    *front = node->next;
    if (*front == NULL) {
        *rear = NULL;
    }
    free(node);
    return 1;
}

static void display(const Node *head)
{
    if (head == NULL) {
        printf("(empty)\n");
        return;
    }

    while (head != NULL) {
        printf("%d", head->data);
        head = head->next;
        if (head != NULL) {
            printf(" -> ");
        }
    }
    printf("\n");
}

static void free_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Node *stack_top = NULL;
    Node *queue_front = NULL;
    Node *queue_rear = NULL;
    int choice = -1;
    int input_error = 0;

    while (choice != 0 && !input_error) {
        int value;

        printf("\n1. Push to stack\n");
        printf("2. Pop from stack\n");
        printf("3. Display stack\n");
        printf("4. Enqueue to queue\n");
        printf("5. Dequeue from queue\n");
        printf("6. Display queue\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1:
            printf("Enter the value to push: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
            } else if (!push(&stack_top, value)) {
                fprintf(stderr, "Unable to allocate memory for the stack.\n");
                input_error = 1;
            } else {
                printf("%d pushed onto the stack.\n", value);
            }
            break;
        case 2:
            if (pop(&stack_top, &value)) {
                printf("Popped from stack: %d\n", value);
            } else {
                printf("Stack is empty.\n");
            }
            break;
        case 3:
            printf("Stack (top to bottom): ");
            display(stack_top);
            break;
        case 4:
            printf("Enter the value to enqueue: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
            } else if (!enqueue(&queue_front, &queue_rear, value)) {
                fprintf(stderr, "Unable to allocate memory for the queue.\n");
                input_error = 1;
            } else {
                printf("%d enqueued.\n", value);
            }
            break;
        case 5:
            if (dequeue(&queue_front, &queue_rear, &value)) {
                printf("Dequeued from queue: %d\n", value);
            } else {
                printf("Queue is empty.\n");
            }
            break;
        case 6:
            printf("Queue (front to rear): ");
            display(queue_front);
            break;
        case 0:
            break;
        default:
            printf("Choose a listed operation.\n");
            break;
        }
    }

    free_list(stack_top);
    free_list(queue_front);
    return input_error ? 1 : 0;
}
