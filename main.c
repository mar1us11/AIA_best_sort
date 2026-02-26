#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

//radix sort
void radix_sort(int32_t *arr, size_t n) {
    if (n <= 1) return;

    int32_t *temp = (int32_t *)malloc(n * sizeof(int32_t));
    if (!temp) {
        printf("Memory allocation failed!\n");
        return;
    }

    uint32_t count[4][256] = {0};

    for (size_t i = 0; i < n; i++) {
        uint32_t v = (uint32_t)arr[i] ^ 0x80000000;
        count[0][ v        & 0xFF]++;
        count[1][(v >>  8) & 0xFF]++;
        count[2][(v >> 16) & 0xFF]++;
        count[3][(v >> 24) & 0xFF]++;
    }

    for (int pass = 0; pass < 4; pass++) {
        uint32_t sum = 0;
        for (int i = 0; i < 256; i++) {
            uint32_t c = count[pass][i];
            count[pass][i] = sum;
            sum += c;
        }
    }

    int32_t *src = arr;
    int32_t *dst = temp;

    for (int pass = 0; pass < 4; pass++) {
        int shift = pass * 8;
        for (size_t i = 0; i < n; i++) {
            uint32_t v = (uint32_t)src[i] ^ 0x80000000;
            uint8_t byte = (v >> shift) & 0xFF;
            dst[count[pass][byte]++] = src[i];
        }
        int32_t *tmp = src;
        src = dst;
        dst = tmp;
    }

    free(temp);
}


int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s input_file [stdout | output_file]\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    if (!in) {
        printf("Failed to open input file\n");
        return 1;
    }

    size_t capacity = 1000000;
    size_t n = 0;
    int32_t *arr = malloc(capacity * sizeof(int32_t));

    if (!arr) {
        printf("Memory allocation failed\n");
        fclose(in);
        return 1;
    }

    while (fscanf(in, "%d", &arr[n]) == 1) {
        n++;
        if (n >= capacity) {
            capacity *= 2;
            int32_t *tmp = realloc(arr, capacity * sizeof(int32_t));
            if (!tmp) {
                printf("Memory reallocation failed\n");
                free(arr);
                fclose(in);
                return 1;
            }
            arr = tmp;
        }
    }

    fclose(in);

    clock_t start_total = clock();

    clock_t start_sort = clock();
    radix_sort(arr, n);
    clock_t end_sort = clock();

    if (argc == 3) {

        if (strcmp(argv[2], "stdout") == 0) {

            for (size_t i = 0; i < n; i++)
                printf("%d\n", arr[i]);

        } else {

            FILE *out = fopen(argv[2], "w");
            if (!out) {
                printf("Failed to open output file\n");
                free(arr);
                return 1;
            }

            for (size_t i = 0; i < n; i++)
                fprintf(out, "%d\n", arr[i]);

            fclose(out);
        }
    }

    clock_t end_total = clock();

    double sort_time =
        (double)(end_sort - start_sort) / CLOCKS_PER_SEC;

    double total_time =
        (double)(end_total - start_total) / CLOCKS_PER_SEC;

    printf("Sorting time only: %.6f seconds\n", sort_time);
    printf("Sorting + output time: %.6f seconds\n", total_time);

    free(arr);
    return 0;
}