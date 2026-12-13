#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *previous;
    struct Node *next;
} Node;

static void free_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

static int append(Node **head, Node **tail, int value)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }

    node->data = value;
    node->previous = *tail;
    node->next = NULL;
    if (*tail == NULL) {
        *head = node;
    } else {
        (*tail)->next = node;
    }
    *tail = node;
    return 1;
}

static int insert_before(Node **head, int target, int value)
{
    Node *current = *head;
    Node *node;

    while (current != NULL && current->data != target) {
        current = current->next;
    }
    if (current == NULL) {
        return -1;
    }

    node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }
    node->data = value;
    node->previous = current->previous;
    node->next = current;

    if (current->previous == NULL) {
        *head = node;
    } else {
        current->previous->next = node;
    }
    current->previous = node;
    return 1;
}

static int delete_value(Node **head, Node **tail, int value)
{
    Node *current = *head;

    while (current != NULL && current->data != value) {
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (current->previous == NULL) {
        *head = current->next;
    } else {
        current->previous->next = current->next;
    }
    if (current->next == NULL) {
        *tail = current->previous;
    } else {
        current->next->previous = current->previous;
    }
    free(current);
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
            printf(" <-> ");
        }
    }
    printf("\n");
}

static int create_list(Node **head, Node **tail)
{
    Node *new_head = NULL;
    Node *new_tail = NULL;
    int count;

    printf("Enter the number of elements: ");
    if (scanf("%d", &count) != 1 || count < 0) {
        fprintf(stderr, "Invalid number of elements.\n");
        return -1;
    }

    printf("Enter %d values:\n", count);
    for (int i = 0; i < count; i++) {
        int value;
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Invalid list value.\n");
            free_list(new_head);
            return -1;
        }
        if (!append(&new_head, &new_tail, value)) {
            fprintf(stderr, "Unable to allocate memory for a list node.\n");
            free_list(new_head);
            return 0;
        }
    }

    free_list(*head);
    *head = new_head;
    *tail = new_tail;
    return 1;
}

int main(void)
{
    Node *head = NULL;
    Node *tail = NULL;
    int choice = -1;
    int input_error = 0;

    while (choice != 0 && !input_error) {
        int result;

        printf("\n1. Create/recreate doubly linked list\n");
        printf("2. Insert a value to the left of a specified value\n");
        printf("3. Delete a specified value\n");
        printf("4. Display list\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1:
            result = create_list(&head, &tail);
            if (result < 0) {
                input_error = 1;
            } else if (result == 1) {
                printf("List created.\n");
            } else {
                input_error = 1;
            }
            break;
        case 2: {
            int value;
            int target;
            printf("Enter the new value and the value to insert before: ");
            if (scanf("%d %d", &value, &target) != 2) {
                fprintf(stderr, "Invalid value or target.\n");
                input_error = 1;
                break;
            }
            result = insert_before(&head, target, value);
            if (result == 1) {
                printf("Element inserted.\n");
            } else if (result < 0) {
                printf("%d was not found in the list.\n", target);
            } else {
                fprintf(stderr, "Unable to allocate memory for a list node.\n");
                input_error = 1;
            }
            break;
        }
        case 3: {
            int value;
            printf("Enter the value to delete: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
            } else if (delete_value(&head, &tail, value)) {
                printf("Deleted the first occurrence of %d.\n", value);
            } else {
                printf("%d was not found in the list.\n", value);
            }
            break;
        }
        case 4:
            printf("List: ");
            display(head);
            break;
        case 0:
            break;
        default:
            printf("Choose a listed operation.\n");
            break;
        }
    }

    free_list(head);
    return input_error ? 1 : 0;
}
