#include <iostream>
#include <matrix/matrix_all.hpp>

int main() {
    using namespace matrix_lib;

    Matrix<double, 2, 2> A;
    A(0, 0) = 4; A(0, 1) = 1;
    A(1, 0) = 1; A(1, 1) = 3;

    Vector<double, 2> b;
    b[0] = 1;
    b[1] = 2;

    auto x = Solve(A, b);
    std::cout << "x = (" << x[0] << ", " << x[1] << ")\n";
    return 0;
}
EOF

using namespace matrix_lib;

int main() {
    Matrix<double, 3, 3> A;
    Vector<double, 3> b;

    double values[3][3] = {
        {10, 1, 1},
        {2, 10, 1},
        {2, 2, 10}
    };

    for (std::size_t i = 0; i < 3; ++i) {
        for (std::size_t j = 0; j < 3; ++j) {
            A(i, j) = values[i][j];
        }
    }

    b[0] = 12;
    b[1] = 13;
    b[2] = 14;

    auto x = Solve(A, b);

    std::cout << "Solution:\n";

    for (std::size_t i = 0; i < 3; ++i) {
        std::cout << "x[" << i << "] = " << x[i] << '\n';
    }
}
