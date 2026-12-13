#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int records;
    int table_size;
    int *addresses;
    int *keys;
    int *table_keys;
    int *occupied;

    printf("Enter the number of records: ");
    if (scanf("%d", &records) != 1 || records < 0) {
        fprintf(stderr, "The number of records cannot be negative.\n");
        return 1;
    }

    printf("Enter the number of hash table locations: ");
    if (scanf("%d", &table_size) != 1 || table_size <= 0) {
        fprintf(stderr, "The table size must be positive.\n");
        return 1;
    }
    if (records > table_size) {
        fprintf(stderr, "There are more records than hash table locations.\n");
        return 1;
    }

    addresses = malloc((size_t)table_size * sizeof(*addresses));
    keys = malloc((size_t)records * sizeof(*keys));
    table_keys = malloc((size_t)table_size * sizeof(*table_keys));
    occupied = calloc((size_t)table_size, sizeof(*occupied));
    if (addresses == NULL || (records > 0 && keys == NULL) ||
        table_keys == NULL || occupied == NULL) {
        fprintf(stderr, "Unable to allocate memory.\n");
        free(addresses);
        free(keys);
        free(table_keys);
        free(occupied);
        return 1;
    }

    printf("Enter the %d two-digit memory addresses:\n", table_size);
    for (int i = 0; i < table_size; i++) {
        if (scanf("%d", &addresses[i]) != 1 ||
            addresses[i] < 0 || addresses[i] > 99) {
            fprintf(stderr, "Each address must be an integer from 0 to 99.\n");
            free(addresses);
            free(keys);
            free(table_keys);
            free(occupied);
            return 1;
        }
        for (int j = 0; j < i; j++) {
            if (addresses[j] == addresses[i]) {
                fprintf(stderr, "Memory addresses must be unique.\n");
                free(addresses);
                free(keys);
                free(table_keys);
                free(occupied);
                return 1;
            }
        }
    }

    printf("Enter the %d four-digit keys:\n", records);
    for (int i = 0; i < records; i++) {
        if (scanf("%d", &keys[i]) != 1 || keys[i] < 1000 || keys[i] > 9999) {
            fprintf(stderr, "Each key must be a four-digit integer.\n");
            free(addresses);
            free(keys);
            free(table_keys);
            free(occupied);
            return 1;
        }
        for (int j = 0; j < i; j++) {
            if (keys[j] == keys[i]) {
                fprintf(stderr, "Keys must be unique.\n");
                free(addresses);
                free(keys);
                free(table_keys);
                free(occupied);
                return 1;
            }
        }
    }

    for (int i = 0; i < records; i++) {
        int slot = keys[i] % table_size;
        int probes = 0;

        while (occupied[slot] && probes < table_size) {
            slot = (slot + 1) % table_size;
            probes++;
        }

        if (probes == table_size) {
            fprintf(stderr, "No free hash table location for key %d.\n", keys[i]);
            free(addresses);
            free(keys);
            free(table_keys);
            free(occupied);
            return 1;
        }

        table_keys[slot] = keys[i];
        occupied[slot] = 1;
        printf("Key %d -> address %02d (slot %d)\n",
               keys[i], addresses[slot], slot);
    }

    printf("Final hash table:\n");
    for (int i = 0; i < table_size; i++) {
        if (occupied[i]) {
            printf("Slot %d, address %02d: key %d\n",
                   i, addresses[i], table_keys[i]);
        } else {
            printf("Slot %d, address %02d: empty\n", i, addresses[i]);
        }
    }

    free(addresses);
    free(keys);
    free(table_keys);
    free(occupied);
    return 0;
}
