#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>

void run_task_1() {
    int size_n = 0;
    double* data_vector = NULL;

    printf("\n--- Task 1: 1D Array Transform & Sum (indexes %% 3) ---\n");
    printf("Enter size of array N: ");
    if (scanf_s("%d", &size_n) != 1 || size_n <= 0) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }

    data_vector = (double*)malloc(size_n * sizeof(double));
    if (data_vector == NULL) {
        return;
    }

    printf("\nOriginal Vector:\n");
    for (int idx = 0; idx < size_n; idx++) {
        data_vector[idx] = (rand() % 10) + 1.0;
        printf("%.2f ", data_vector[idx]);
    }
    printf("\n");

    double total_sum = 0.0;
    printf("\nTransformed Vector (exp(i / d[i])):\n");
    for (int idx = 0; idx < size_n; idx++) {
        data_vector[idx] = exp((double)idx / data_vector[idx]);
        printf("%.2f ", data_vector[idx]);

        if (idx % 3 == 0) {
            total_sum += data_vector[idx];
        }
    }
    printf("\n");

    printf("\n*** Result: Sum of elements with index mod 3 == 0: %.4f ***\n", total_sum);

    free(data_vector);
}

void cleanup_matrix(double** matrix, int num_rows) {
    if (matrix != NULL) {
        for (int i = 0; i < num_rows; i++) {
            if (matrix[i] != NULL) {
                free(matrix[i]);
            }
        }
        free(matrix);
    }
}

void run_task_2() {
    int num_rows, num_cols;
    double** data_matrix = NULL;

    printf("\n--- Task 2: 2D Matrix Logic & Min Diagonal 3x3 ---\n");
    printf("Enter rows (M) and cols (N) [must be >= 3]: ");
    if (scanf_s("%d %d", &num_rows, &num_cols) != 2 || num_rows < 3 || num_cols < 3) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }

    data_matrix = (double**)malloc(num_rows * sizeof(double*));
    if (data_matrix == NULL) {
        return;
    }
    for (int r = 0; r < num_rows; r++) {
        data_matrix[r] = (double*)malloc(num_cols * sizeof(double));
        if (data_matrix[r] == NULL) {
            cleanup_matrix(data_matrix, r);
            return;
        }
    }

    printf("\nGenerated Matrix (M=%d, N=%d):\n", num_rows, num_cols);
    for (int r = 0; r < num_rows; r++) {
        for (int c = 0; c < num_cols; c++) {
            if (r >= c) {
                data_matrix[r][c] = pow((double)r, (double)c);
            }
            else {
                data_matrix[r][c] = pow((double)c, (double)r);
            }
            printf("%10.0f ", data_matrix[r][c]);
        }
        printf("\n");
    }

    double min_diag_sum = DBL_MAX;
    int min_row_start = -1, min_col_start = -1;

    for (int r_start = 0; r_start <= num_rows - 3; r_start++) {
        for (int c_start = 0; c_start <= num_cols - 3; c_start++) {
            double current_sum = data_matrix[r_start][c_start]
                + data_matrix[r_start + 1][c_start + 1]
                + data_matrix[r_start + 2][c_start + 2];

            if (current_sum < min_diag_sum) {
                min_diag_sum = current_sum;
                min_row_start = r_start;
                min_col_start = c_start;
            }
        }
    }

    if (min_row_start != -1) {
        printf("\nSubmatrix 3x3 (Starting at [%d,%d]) with Minimal Diagonal Sum (%.0f):\n",
            min_row_start, min_col_start, min_diag_sum);
        for (int r_offset = 0; r_offset < 3; r_offset++) {
            for (int c_offset = 0; c_offset < 3; c_offset++) {
                printf("%10.0f ", data_matrix[min_row_start + r_offset][min_col_start + c_offset]);
            }
            printf("\n");
        }
    }

    cleanup_matrix(data_matrix, num_rows);
}

int main() {
    srand((unsigned int)time(NULL));

    int menu_choice;

    do {
        printf("\n==================================\n");
        printf("--- C Programming Assignments (Variant 3) ---\n");
        printf("==================================\n");
        printf("1. Run Task 1 (1D Array)\n");
        printf("2. Run Task 2 (2D Matrix)\n");
        printf("0. Exit Program\n");
        printf("----------------------------------\n");
        printf("Select option: ");

        if (scanf_s("%d", &menu_choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            menu_choice = -1;
            continue;
        }

        switch (menu_choice) {
        case 1:
            run_task_1();
            break;
        case 2:
            run_task_2();
            break;
        case 0:
            printf("\n--- Program Exit ---\n");
            break;
        default:
            printf("\n>>> Unknown choice. Please select 0, 1, or 2.\n");
        }
    } while (menu_choice != 0);

    return 0;
}