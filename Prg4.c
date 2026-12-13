#include <stdio.h>

#define STACK_CAPACITY 100

static void display_stack(const int stack[], int top)
{
    if (top < 0) {
        printf("(empty)\n");
        return;
    }

    for (int i = top; i >= 0; i--) {
        printf("%d", stack[i]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
}

int main(void)
{
    int stack[STACK_CAPACITY];
    int top = -1;
    int choice = -1;
    int input_error = 0;

    while (choice != 0 && !input_error) {
        printf("\n1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek at top\n");
        printf("4. Display stack\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1: {
            int value;
            if (top == STACK_CAPACITY - 1) {
                printf("Stack is full.\n");
                break;
            }
            printf("Enter the value to push: ");
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
                break;
            }
            stack[++top] = value;
            printf("%d pushed onto the stack.\n", value);
            break;
        }
        case 2:
            if (top < 0) {
                printf("Stack is empty.\n");
            } else {
                printf("Popped value: %d\n", stack[top--]);
            }
            break;
        case 3:
            if (top < 0) {
                printf("Stack is empty.\n");
            } else {
                printf("Top value: %d\n", stack[top]);
            }
            break;
        case 4:
            printf("Stack (top to bottom): ");
            display_stack(stack, top);
            break;
        case 0:
            break;
        default:
            printf("Choose a listed operation.\n");
            break;
        }
    }

    return input_error ? 1 : 0;
}
