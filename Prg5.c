#include <stdio.h>

#define CAPACITY 100

static void display(const int values[], int count)
{
    if (count == 0) {
        printf("(empty)\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("%d", values[i]);
        if (i + 1 < count) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(void)
{
    int values[CAPACITY];
    int count = 0;
    int choice = -1;
    int input_error = 0;

    while (choice != 0 && !input_error) {
        printf("\n1. Create/recreate array\n");
        printf("2. Display array\n");
        printf("3. Insert at position (positions start at 1)\n");
        printf("4. Delete at position\n");
        printf("5. Search for a value\n");
        printf("6. Update value at position\n");
        printf("7. Reverse array\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\n");
            input_error = 1;
            break;
        }

        switch (choice) {
        case 1: {
            int new_values[CAPACITY];
            int new_count;

            printf("Enter the number of elements (0 to %d): ", CAPACITY);
            if (scanf("%d", &new_count) != 1 ||
                new_count < 0 || new_count > CAPACITY) {
                fprintf(stderr, "Invalid number of elements.\n");
                input_error = 1;
                break;
            }

            printf("Enter %d values:\n", new_count);
            for (int i = 0; i < new_count; i++) {
                if (scanf("%d", &new_values[i]) != 1) {
                    fprintf(stderr, "Invalid array value.\n");
                    input_error = 1;
                    break;
                }
            }
            if (!input_error) {
                for (int i = 0; i < new_count; i++) {
                    values[i] = new_values[i];
                }
                count = new_count;
                printf("Array created with %d elements.\n", count);
            }
            break;
        }
        case 2:
            printf("Array: ");
            display(values, count);
            break;
        case 3: {
            int position;
            int value;

            if (count == CAPACITY) {
                printf("Array is full.\n");
                break;
            }
            printf("Enter the position and value: ");
            if (scanf("%d %d", &position, &value) != 2) {
                fprintf(stderr, "Invalid position or value.\n");
                input_error = 1;
                break;
            }
            if (position < 1 || position > count + 1) {
                printf("Position is out of range.\n");
                break;
            }
            for (int i = count; i >= position; i--) {
                values[i] = values[i - 1];
            }
            values[position - 1] = value;
            count++;
            printf("Value inserted.\n");
            break;
        }
        case 4: {
            int position;

            printf("Enter the position to delete: ");
            if (scanf("%d", &position) != 1) {
                fprintf(stderr, "Invalid position.\n");
                input_error = 1;
                break;
            }
            if (position < 1 || position > count) {
                printf("Position is out of range.\n");
                break;
            }
            printf("Deleted value: %d\n", values[position - 1]);
            for (int i = position - 1; i < count - 1; i++) {
                values[i] = values[i + 1];
            }
            count--;
            break;
        }
        case 5: {
            int target;
            int found = 0;

            printf("Enter the value to search for: ");
            if (scanf("%d", &target) != 1) {
                fprintf(stderr, "Invalid value.\n");
                input_error = 1;
                break;
            }
            for (int i = 0; i < count; i++) {
                if (values[i] == target) {
                    printf("%d found at position %d.\n", target, i + 1);
                    found = 1;
                }
            }
            if (!found) {
                printf("%d was not found in the array.\n", target);
            }
            break;
        }
        case 6: {
            int position;
            int value;

            printf("Enter the position and new value: ");
            if (scanf("%d %d", &position, &value) != 2) {
                fprintf(stderr, "Invalid position or value.\n");
                input_error = 1;
                break;
            }
            if (position < 1 || position > count) {
                printf("Position is out of range.\n");
                break;
            }
            values[position - 1] = value;
            printf("Value updated.\n");
            break;
        }
        case 7:
            for (int i = 0; i < count / 2; i++) {
                int temp = values[i];
                values[i] = values[count - 1 - i];
                values[count - 1 - i] = temp;
            }
            printf("Array reversed.\n");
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
