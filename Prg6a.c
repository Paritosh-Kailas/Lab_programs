#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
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

static int append(Node **head, int value)
{
    Node *node = malloc(sizeof(*node));
    Node *tail;

    if (node == NULL) {
        return 0;
    }
    node->data = value;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
        return 1;
    }

    tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
    return 1;
}

static int insert_at(Node **head, int position, int value)
{
    Node *previous = NULL;
    Node *node;

    if (position < 1) {
        return -1;
    }

    if (position > 1) {
        previous = *head;
        for (int i = 1; i < position - 1 && previous != NULL; i++) {
            previous = previous->next;
        }
        if (previous == NULL) {
            return -1;
        }
    }

    node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }
    node->data = value;

    if (previous == NULL) {
        node->next = *head;
        *head = node;
    } else {
        node->next = previous->next;
        previous->next = node;
    }
    return 1;
}

static int delete_first(Node **head, int *deleted_value)
{
    Node *node;

    if (*head == NULL) {
        return 0;
    }
    node = *head;
    *deleted_value = node->data;
    *head = node->next;
    free(node);
    return 1;
}

static int delete_value(Node **head, int value)
{
    Node *current = *head;
    Node *previous = NULL;

    while (current != NULL && current->data != value) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    return 1;
}

static int delete_last(Node **head, int *deleted_value)
{
    Node *current = *head;
    Node *previous = NULL;

    if (current == NULL) {
        return 0;
    }
    while (current->next != NULL) {
        previous = current;
        current = current->next;
    }

    *deleted_value = current->data;
    if (previous == NULL) {
        *head = NULL;
    } else {
        previous->next = NULL;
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
            printf(" -> ");
        }
    }
    printf("\n");
}

static int create_list(Node **head)
{
    Node *new_head = NULL;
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
        if (!append(&new_head, value)) {
            fprintf(stderr, "Unable to allocate memory for a list node.\n");
            free_list(new_head);
            return 0;
        }
    }

    free_list(*head);
    *head = new_head;
    return 1;
}

int main(void)
{
    Node *head = NULL;
    int choice = -1;
    int input_error = 0;

    while (choice != 0 && !input_error) {
        int value;
        int result;

        printf("\n1. Create/recreate list\n");
        printf("2. Insert at beginning\n");
        printf("3. Insert at position (positions start at 1)\n");
        printf("4. Insert at end\n");
        printf("5. Delete first element\n");
        printf("6. Delete specified value\n");
        printf("7. Delete last element\n");
        printf("8. Display list\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1:
            result = create_list(&head);
            if (result < 0) {
                input_error = 1;
            } else if (result == 1) {
                printf("List created.\n");
            } else {
                input_error = 1;
            }
            break;
        case 2:
            printf("Enter the value: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
                break;
            }
            result = insert_at(&head, 1, value);
            if (result == 1) {
                printf("Element inserted.\n");
            } else {
                fprintf(stderr, "Unable to allocate memory for a list node.\n");
                input_error = 1;
            }
            break;
        case 3: {
            int position;
            printf("Enter the position and value: ");
            if (scanf("%d %d", &position, &value) != 2) {
                fprintf(stderr, "Invalid position or value.\n");
                input_error = 1;
                break;
            }
            result = insert_at(&head, position, value);
            if (result == 1) {
                printf("Element inserted.\n");
            } else if (result < 0) {
                printf("Position is out of range.\n");
            } else {
                fprintf(stderr, "Unable to allocate memory for a list node.\n");
                input_error = 1;
            }
            break;
        }
        case 4:
            printf("Enter the value: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
            } else if (append(&head, value)) {
                printf("Element inserted.\n");
            } else {
                fprintf(stderr, "Unable to allocate memory for a list node.\n");
                input_error = 1;
            }
            break;
        case 5:
            if (delete_first(&head, &value)) {
                printf("Deleted: %d\n", value);
            } else {
                printf("List is empty.\n");
            }
            break;
        case 6:
            printf("Enter the value to delete: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
            } else if (delete_value(&head, value)) {
                printf("Deleted the first occurrence of %d.\n", value);
            } else {
                printf("%d was not found in the list.\n", value);
            }
            break;
        case 7:
            if (delete_last(&head, &value)) {
                printf("Deleted: %d\n", value);
            } else {
                printf("List is empty.\n");
            }
            break;
        case 8:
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
