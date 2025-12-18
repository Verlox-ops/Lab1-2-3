#include <stdio.h>
#include <math.h>
#include <float.h>

int main() {
    double x, y, min_y, max_y;
    double a = 2.0, b = 12.0, h = 0.2;
    int first_iter = 1;

    printf("--- Task 1: Function y=f(x) ---\n");
    printf("   x      |      y\n");
    printf("----------|----------\n");

    for (x = a; x <= b + h / 100.0; x += h) {
        if (x < 4) {
            y = x * log(4 - x);
        } else if (x >= 4 && x <= 10) {
            y = (x + 2) / (x - 1);
        } else {
            y = log(x - 1);
        }

        if (first_iter) {
            min_y = y;
            max_y = y;
            first_iter = 0;
        } else {
            if (y < min_y) min_y = y;
            if (y > max_y) max_y = y;
        }

        printf("%8.2f  | %8.4f\n", x, y);
    }
    printf("\nMin y: %.4f\nMax y: %.4f\n\n", min_y, max_y);

    double x2, y2, z, min_z, max_z;
    double x_start = 1.0, x_end = 3.0, hx = 0.1;
    double y_start = -4.0, y_end = 4.0, hy = 0.2;
    int valid_z_found = 0;

    printf("--- Task 2: Function z=f(x,y) ---\n");
    printf("   x      |    y     |      z\n");
    printf("----------|----------|----------\n");

    for (x2 = x_start; x2 <= x_end + hx / 100.0; x2 += hx) {
        for (y2 = y_start; y2 <= y_end + hy / 100.0; y2 += hy) {
            if (x2 - y2 >= 0) {
                z = exp(sqrt(x2 - y2)) * (x2 + y2);

                if (!valid_z_found) {
                    min_z = z;
                    max_z = z;
                    valid_z_found = 1;
                } else {
                    if (z < min_z) min_z = z;
                    if (z > max_z) max_z = z;
                }
                printf("%8.2f  | %8.2f  | %8.4f\n", x2, y2, z);
            }
        }
    }

    if (valid_z_found) {
        printf("\nMin z: %.4f\nMax z: %.4f\n", min_z, max_z);
    } else {
        printf("\nNo valid points for z (domain error).\n");
    }

    return 0;
}