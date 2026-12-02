#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Insertion Sort */
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* Merge Sort */
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

/* generate ascending, descending, random order */
void fill_ascending(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = i;
}

void fill_descending(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = n - i;
}

void fill_random(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand();
}

/* measure time for insertion sort in ms*/
double measure_sort_time(void (*sort_func)(int[], int), int arr[], int n) {
    int *copy = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    clock_t start = clock();
    sort_func(copy, n);
    clock_t end = clock();

    free(copy);
    return (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

/* measure time for merge sort in ms*/
double measure_merge_time(int arr[], int n) {
    int *copy = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    clock_t start = clock();
    merge_sort(copy, 0, n - 1);
    clock_t end = clock();

    free(copy);
    return (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

/* execute experiments */
int main() {
    srand(time(NULL));

    int sizes[] = {32, 64, 512, 1000, 5000, 10000, 20000, 50000};
    int tests = sizeof(sizes) / sizeof(sizes[0]);

    printf("Order, Size, Insertion(ms), Merge(ms)\n");

    for (int t = 0; t < 3; t++) {
        for (int i = 0; i < tests; i++) {
            int n = sizes[i];
            int *arr = malloc(n * sizeof(int));

            if (t == 0) fill_ascending(arr, n);
            if (t == 1) fill_random(arr, n);
            if (t == 2) fill_descending(arr, n);

            double t_insertion = measure_sort_time(insertion_sort, arr, n);
            double t_merge = measure_merge_time(arr, n);

            if (t == 0) printf("Ascending, %d, %.4f, %.4f\n", n, t_insertion, t_merge);
            if (t == 1) printf("Random, %d, %.4f, %.4f\n", n, t_insertion, t_merge);
            if (t == 2) printf("Descending, %d, %.4f, %.4f\n", n, t_insertion, t_merge);

            free(arr);
        }
    }

    return 0;
}
