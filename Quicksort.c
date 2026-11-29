#include <stdio.h>

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(int values[], int low, int high) {
    int pivot = values[high];
    int smaller = low - 1;

    for (int i = low; i < high; i++) {
        if (values[i] <= pivot) {
            smaller++;
            swap(&values[smaller], &values[i]);
        }
    }

    swap(&values[smaller + 1], &values[high]);
    return smaller + 1;
}

static void quick_sort(int values[], int low, int high) {
    if (low < high) {
        int pivot_index = partition(values, low, high);
        quick_sort(values, low, pivot_index - 1);
        quick_sort(values, pivot_index + 1, high);
    }
}

int main(void) {
    int values[] = {10, 7, 8, 9, 1, 5};
    int count = (int)(sizeof(values) / sizeof(values[0]));

    quick_sort(values, 0, count - 1);

    for (int i = 0; i < count; i++) {
        printf("%d%s", values[i], i == count - 1 ? "\n" : " ");
    }

    return 0;
}