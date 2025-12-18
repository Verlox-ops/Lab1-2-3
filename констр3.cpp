#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int *arr = NULL;
    int arr_size = 0;
    int **matrix = NULL;
    int rows = 0, cols = 0;
    int choice;
    int i, j, k;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Generate Array (Dynamic, 100-200 elements)\n");
        printf("2. Count negative numbers > threshold\n");
        printf("3. Calculate L-norm (Sum of squares)\n");
        printf("4. Find Min and Max\n");
        printf("5. Linear Search\n");
        printf("6. Bubble Sort\n");
        printf("7. Binary Search\n");
        printf("8. Generate Matrix MxN\n");
        printf("9. Find Min/Max in Matrix\n");
        printf("10. Draw Smiley (Byte Matrix)\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                if (arr) free(arr);
                arr_size = rand() % 101 + 100;
                arr = (int*)malloc(arr_size * sizeof(int));
                if (!arr) {
                    printf("Memory allocation failed\n");
                    exit(1);
                }
                printf("Generated array of size %d:\n", arr_size);
                for (i = 0; i < arr_size; i++) {
                    arr[i] = rand() % 3001 - 1000;
                    if (i < 10) printf("%d ", arr[i]);
                }
                printf("...\n");
                break;
            }
            case 2: {
                if (!arr) {
                    printf("Array not generated! Run option 1 first.\n");
                    break;
                }
                int threshold, count = 0;
                printf("Enter threshold: ");
                scanf("%d", &threshold);
                for (i = 0; i < arr_size; i++) {
                    if (arr[i] < 0 && arr[i] > threshold) {
                        count++;
                    }
                }
                printf("Count of negative numbers > %d: %d\n", threshold, count);
                break;
            }
            case 3: {
                if (!arr) {
                    printf("Array not generated!\n");
                    break;
                }
                unsigned long long l_norm = 0;
                for (i = 0; i < arr_size; i++) {
                    l_norm += (long long)arr[i] * arr[i];
                }
                printf("L-norm (Sum of squares): %llu\n", l_norm);
                break;
            }
            case 4: {
                if (!arr) {
                    printf("Array not generated!\n");
                    break;
                }
                int min = arr[0], max = arr[0];
                for (i = 1; i < arr_size; i++) {
                    if (arr[i] < min) min = arr[i];
                    if (arr[i] > max) max = arr[i];
                }
                printf("Min: %d, Max: %d\n", min, max);
                break;
            }
            case 5: {
                if (!arr) {
                    printf("Array not generated!\n");
                    break;
                }
                int target, found = -1;
                printf("Enter element to search: ");
                scanf("%d", &target);
                for (i = 0; i < arr_size; i++) {
                    if (arr[i] == target) {
                        found = i;
                        break;
                    }
                }
                if (found != -1) printf("Element found at index %d\n", found);
                else printf("Element not found\n");
                break;
            }
            case 6: {
                if (!arr) {
                    printf("Array not generated!\n");
                    break;
                }
                for (i = 0; i < arr_size - 1; i++) {
                    for (j = 0; j < arr_size - i - 1; j++) {
                        if (arr[j] > arr[j + 1]) {
                            int temp = arr[j];
                            arr[j] = arr[j + 1];
                            arr[j + 1] = temp;
                        }
                    }
                }
                printf("Array sorted.\n");
                for (i = 0; i < 10 && i < arr_size; i++) printf("%d ", arr[i]);
                printf("...\n");
                break;
            }
            case 7: {
                if (!arr) {
                    printf("Array not generated!\n");
                    break;
                }
                int target, low = 0, high = arr_size - 1, mid, found = -1;
                printf("Enter element to binary search (ensure array is sorted): ");
                scanf("%d", &target);
                while (low <= high) {
                    mid = low + (high - low) / 2;
                    if (arr[mid] == target) {
                        found = mid;
                        break;
                    }
                    if (arr[mid] < target) low = mid + 1;
                    else high = mid - 1;
                }
                if (found != -1) printf("Element found at index %d\n", found);
                else printf("Element not found\n");
                break;
            }
            case 8: {
                if (matrix) {
                    for(i = 0; i < rows; i++) free(matrix[i]);
                    free(matrix);
                }
                printf("Enter rows (M) and cols (N): ");
                scanf("%d %d", &rows, &cols);
                matrix = (int**)malloc(rows * sizeof(int*));
                for (i = 0; i < rows; i++) {
                    matrix[i] = (int*)malloc(cols * sizeof(int));
                    for (j = 0; j < cols; j++) {
                        matrix[i][j] = rand() % 201 - 100;
                    }
                }
                printf("Matrix generated:\n");
                for (i = 0; i < rows; i++) {
                    for (j = 0; j < cols; j++) printf("%4d ", matrix[i][j]);
                    printf("\n");
                }
                break;
            }
            case 9: {
                if (!matrix) {
                    printf("Matrix not generated! Run option 8 first.\n");
                    break;
                }
                int min = matrix[0][0], max = matrix[0][0];
                int min_r = 0, min_c = 0, max_r = 0, max_c = 0;
                for (i = 0; i < rows; i++) {
                    for (j = 0; j < cols; j++) {
                        if (matrix[i][j] < min) {
                            min = matrix[i][j];
                            min_r = i; min_c = j;
                        }
                        if (matrix[i][j] > max) {
                            max = matrix[i][j];
                            max_r = i; max_c = j;
                        }
                    }
                }
                printf("Min: %d at [%d][%d]\n", min, min_r, min_c);
                printf("Max: %d at [%d][%d]\n", max, max_r, max_c);
                break;
            }
            case 10: {
                int s_size = 8;
                int **smile = (int**)malloc(s_size * sizeof(int*));
                int pattern[8][8] = {
                    {0,0,0,1,1,0,0,0},
                    {0,0,1,0,0,1,0,0},
                    {0,1,0,0,0,0,1,0},
                    {1,0,1,0,0,1,0,1},
                    {1,0,0,0,0,0,0,1},
                    {1,0,1,0,0,1,0,1},
                    {0,1,0,1,1,0,1,0},
                    {0,0,1,0,0,1,0,0}
                };
                for(i = 0; i < s_size; i++) {
                    smile[i] = (int*)malloc(s_size * sizeof(int));
                    for(j = 0; j < s_size; j++) {
                        smile[i][j] = pattern[i][j];
                    }
                }
                printf("Smiley Face:\n");
                for(i = 0; i < s_size; i++) {
                    for(j = 0; j < s_size; j++) {
                        printf("%c ", smile[i][j] ? '@' : ' ');
                    }
                    printf("\n");
                }
                for(i = 0; i < s_size; i++) free(smile[i]);
                free(smile);
                break;
            }
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);

    if (arr) free(arr);
    if (matrix) {
        for(i = 0; i < rows; i++) free(matrix[i]);
        free(matrix);
    }

    return 0;
}