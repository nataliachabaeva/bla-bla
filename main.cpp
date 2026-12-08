#include "matrix.h"
#include "vector.h"
#include <iostream>

int main() {
    Matrix A(2);
    A[0][0] = 0.8;
    A[0][1] = 0.1;
    A[1][0] = 0.2;
    A[1][1] = 0.9;

    Vector b(2);
    b[0] = 0.9;
    b[1] = 1.1;

    Vector x = solve(A, b);

    for (int i = 0; i < x.size(); i++) {
        std::cout << x[i] << " ";
    }

    return 0;
}
