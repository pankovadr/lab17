#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "lab.h"

double calculate_average(double arr[], int size) {
    if (size == 0) return 0.0;
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

int count_less_than_average(double arr[], int size) {
    double avg = calculate_average(arr, size);
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] < avg) count++;
    }
    return count;
}

int hasDuplicates(const double* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (fabs(a[i] - a[j]) < 0.000001) {
                return 1;
            }
        }
    }
    return 0;
}

double* full_elements(double* ptr_array, int size, double h) {
    printf("Массив заполняется по формуле y = x^2 + 3x - 1 на интервале [0; 2] с шагом %.2f\n", h);
    double x = 0.0;
    for (int i = 0; i < size; i++) {
        ptr_array[i] = (x * x) + (3.0 * x) - 1.0;
        x += h;
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        if (ptr_array[i] < 0) {
            new_array[i] = 0.0;
        }
        else {
            new_array[i] = ptr_array[i];
        }
    }
    return new_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2lf ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

int delete_less_than_average(double* ptr_arr, int size) {
    double avg = calculate_average(ptr_arr, size);
    int new_size = 0;

    for (int i = 0; i < size; i++) {
        if (ptr_arr[i] >= avg) {
            ptr_arr[new_size] = ptr_arr[i];
            new_size++;
        }
    }
    return new_size;
}

int insert_after_positives(double** ptr_array, int size) {
    int count_pos = 0;
    for (int i = 0; i < size; i++) {
        if ((*ptr_array)[i] > 0) count_pos++;
    }

    if (count_pos == 0) return size;

    int new_size = size + count_pos;
    double* new_arr = (double*)malloc(new_size * sizeof(double));
    if (new_arr == NULL) return size;

    int j = 0;
    for (int i = 0; i < size; i++) {
        new_arr[j++] = (*ptr_array)[i];
        if ((*ptr_array)[i] > 0) {
            new_arr[j++] = -999.0;
        }
    }

    free(*ptr_array);
    *ptr_array = new_arr;
    return new_size;
}

void task1() {
    printf("\n--- ЗАДАНИЕ 1 ---\n");
    double* ptr_array;
    int size;
    double h;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) return;

    printf("Введите шаг h (например, 0.2): ");
    scanf("%lf", &h);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) return;

    full_elements(ptr_array, size, h);

    if (hasDuplicates(ptr_array, size)) {
        printf("Внимание: есть повторяющиеся элементы!\n");
    }
    else {
        printf("Все элементы уникальны.\n");
    }

    printf("[ДЗ 13] Среднее: %.2f\n", calculate_average(ptr_array, size));
    printf("[ДЗ 13] Элементов меньше среднего: %d\n", count_less_than_average(ptr_array, size));

    double* new_array = calc_elements(ptr_array, size);
    if (new_array == NULL) { free(ptr_array); return; }

    printf("Исходный массив: ");
    put_elements(ptr_array, size);
    printf("Преобразованный: ");
    put_elements(new_array, size);

    free(ptr_array);
    free(new_array);
}

void task2() {
    printf("\n--- ЗАДАНИЕ 2 ---\n");
    double* ptr_array;
    int size;
    double h;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) return;

    printf("Введите шаг h: ");
    scanf("%lf", &h);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) return;

    full_elements(ptr_array, size, h);

    printf("Исходный массив: ");
    put_elements(ptr_array, size);

    int size_after_delete = delete_less_than_average(ptr_array, size);
    printf("После удаления: ");


    put_elements(ptr_array, size_after_delete);

    int final_size = insert_after_positives(&ptr_array, size_after_delete);

    printf("После вставки -999: ");
    put_elements(ptr_array, final_size);

    free(ptr_array);
}