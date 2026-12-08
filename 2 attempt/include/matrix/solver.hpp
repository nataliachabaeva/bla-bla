#pragma once
#include <cstddef>
#include <stdexcept>

#include "matrix.hpp"
#include "vector.hpp"


namespace matrix_lib {

template <typename T, std::size_t N>
Vector<T, N> Solve(
    Matrix<T, N, N>& A,
    Vector<T, N>& b,
    Vector<T, N> initial = {},
    T eps = T(1e-6),
    std::size_t max_iterations = 10000
) {
    Vector<T, N> x = initial;
    Vector<T, N> next;

    for (std::size_t iteration = 0;
         iteration < max_iterations;
         ++iteration) {

        for (std::size_t i = 0; i < N; ++i) {
            if (A(i, i) == T{}) {
                throw std::domain_error("Zero diagonal element");
            }

            T sum = T{};

            for (std::size_t j = 0; j < N; ++j) {
                if (i != j) {
                    sum += A(i, j) * x[j];
                }
            }

            next[i] = (b[i] - sum) / A(i, i);
        }

        T diff = T{};

        for (std::size_t i = 0; i < N; ++i) {
            T delta = next[i] - x[i];
            diff += delta * delta;
        }

        using std::sqrt;
        diff = sqrt(diff);

        if (diff < eps) {
            return next;
        }

        x = next;
    }

    throw "did not converge";
}
}