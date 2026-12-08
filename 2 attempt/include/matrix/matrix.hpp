#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace matrix_lib {

template <typename T, size_t N, size_t M>
class Matrix {
  public:
    using SizeType = size_t;
    constexpr std::pair<SizeType, SizeType> size() { return {N, M}; }

    T& operator()(SizeType i, SizeType j) { return arr_[GetIndex_(i, j)]; }

    Matrix& operator*=(T c) {
        DoAction_([c](SizeType, T& num) { num *= c; });
        return *this;
    }
    Matrix& operator/=(T c) {
        if (c == T{}) throw "can't devide by zero";  // ?
        return ((*this) *= (T(1) / c));
    }

    Matrix& operator+=(const Matrix& other) {
        DoAction_([&](SizeType i, T& num) { num += other.arr_[i]; });
        return *this;
    }
    Matrix& operator-=(Matrix& other) {
        DoAction_([&](SizeType i, T& num) { num -= other.arr_[i]; });
        return *this;
    }
    Matrix operator+(Matrix& other) { return Matrix(*this) += other; }
    Matrix operator-(Matrix& other) { return Matrix(*this) -= other; }
    template <SizeType K>
    Matrix<T, N, K> operator*(Matrix<T, M, K>& other) {
        Matrix<T, N, K> ans;  // prevent assigning zeros?

        for (SizeType n = 0; n < N; ++n) {
            for (SizeType k = 0; k < K; ++k) {
                for (SizeType m = 0; m < M; ++m) {
                    ans(n, k) += (*this)(n, m) * other(m, k);
                }
            }
        }

        return ans;
    }

    bool is_diag_d() {
        static_assert(N == M, "matrix has to be square");
        T sum = 0;
        for (SizeType i = 0; i < N; ++i) {
            for (SizeType j = 0; j < M; ++j) { sum += (*this)(i, j); }
            sum -= 2 * (*this)(i, i);
            if (sum <= 0) { return false; }
            sum = 0;
        }
        return true;
    }
  private:
    SizeType GetIndex_(SizeType i, SizeType j) {
        if (i >= N || j >= M) { throw std::out_of_range("i >= N || j >= M"); }
        return i * M + j;
    }
    template <typename F>
    void DoAction_(F f) {
        for (SizeType i = 0; i < N * M; ++i) { f(i, arr_[i]); }
    }
  private:
    std::array<T, N * M> arr_{};
};

}