#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main() {
    double a = 0.0;
    double b = M_PI;
    int n_fixed = 6;
    double eps = 0.0001;
    int k = 11;

    double h = (b - a) / (k - 1);
    double x, exact, sn, se, term;
    int i, m;

    printf("|   x    |  Exact   | S(n=%d)  | S(eps)   | Terms |\n", n_fixed);
    printf("|--------|----------|----------|----------|-------|\n");

    for (i = 0; i < k; ++i) {
        x = a + i * h;

        exact = sin(x);

        sn = 0.0;
        term = x;
        for (m = 0; m < n_fixed; ++m) {
            sn += term;
            term *= -x * x / ((2 * m + 2) * (2 * m + 3));
        }

        se = 0.0;
        term = x;
        m = 0;
        while (fabs(term) > eps) {
            se += term;
            term *= -x * x / ((2 * m + 2) * (2 * m + 3));
            m++;
        }

        printf("| %6.4f | %8.5f | %8.5f | %8.5f | %5d |\n", x, exact, sn, se, m);
    }

    return 0;
}