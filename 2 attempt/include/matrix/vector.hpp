#pragma once
#include <cstddef>
#include "matrix.hpp"

namespace matrix_lib {

template <typename T, size_t N>
class Vector: public Matrix<T, 1, N> {
  private:
    using Parent = Matrix<T, 1, N>;
    using typename Parent::SizeType;
  public:
    SizeType size() {return Parent::size().second; }
    T& operator[](SizeType i) { return (*this)(0, i); }
};
}