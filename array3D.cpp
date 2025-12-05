#include "array3D.h"
using namespace std;

int Array3D::index(int i, int j, int k) const {
    return i * (yDim * zDim) + j * zDim + k;
}

Array3D::Array3D() : xDim(0), yDim(0), zDim(0), data() {}

Array3D::Array3D(int X) : xDim(X), yDim(1), zDim(1), data(X) {}

Array3D::Array3D(int X, int Y) : xDim(X), yDim(Y), zDim(1), data(X * Y) {}

Array3D::Array3D(int X, int Y, int Z)
    : xDim(X), yDim(Y), zDim(Z), data(X * Y * Z) {}

bool Array3D::is0D() const { return xDim == 0 && yDim == 0 && zDim == 0; }

int Array3D::dimX() const { return xDim; }
int Array3D::dimY() const { return yDim; }
int Array3D::dimZ() const { return zDim; }

int& Array3D::operator()(int i, int j, int k) {
    return data[index(i, j, k)];
}

const int& Array3D::operator()(int i, int j, int k) const {
    return data[index(i, j, k)];
}

Array3D Array3D::operator()(int i, int j) const {
    Array3D slice(zDim);
    for (int k = 0; k < zDim; k++)
        slice(k, 0, 0) = (*this)(i, j, k);
    return slice;
}

Array3D Array3D::operator()(int i) const {
    Array3D slice(yDim, zDim);
    for (int j = 0; j < yDim; j++)
        for (int k = 0; k < zDim; k++)
            slice(j, k, 0) = (*this)(i, j, k);
    return slice;
}

ostream& operator<<(ostream& os, const Array3D& A) {
    if (A.is0D()) {
        os << "[empty]";
        return os;
    }

    for (int i = 0; i < A.xDim; i++) {
        os << "Slice " << i << ":\n";
        for (int j = 0; j < A.yDim; j++) {
            for (int k = 0; k < A.zDim; k++)
                os << A(i, j, k) << " ";
            os << "\n";
        }
        os << "\n";
    }
    return os;
}

istream& operator>>(istream& is, Array3D& A) {
    for (int i = 0; i < A.xDim; i++)
        for (int j = 0; j < A.yDim; j++)
            for (int k = 0; k < A.zDim; k++)
                is >> A(i, j, k);
    return is;
}

Array3D Array3D::transpose() const {
    if (zDim != 1)
        return *this;

    Array3D T(yDim, xDim);
    for (int i = 0; i < xDim; i++)
        for (int j = 0; j < yDim; j++)
            T(j, i, 0) = (*this)(i, j, 0);

    return T;
}

Array3D Array3D::operator+(const Array3D& B) const {
    if ((xDim > 0) + (yDim > 0) + (zDim > 0) +
        (B.xDim > 0) + (B.yDim > 0) + (B.zDim > 0) > 3)
        return Array3D();

    if (xDim == B.xDim && yDim == B.yDim && zDim > 0 && B.zDim == 1)
        return concatAlongZ(*this, B);

    if (xDim == B.xDim && yDim > 0 && zDim > 0 &&
        B.yDim == 1 && B.zDim == 1)
        return concatAlongY(*this, B);

    if (xDim == B.xDim && yDim > 0 && zDim == 1 &&
        B.yDim == 1 && B.zDim == 1)
        return concatAlongY(*this, B);

    if (yDim == 1 && zDim == 1 && B.yDim == 1 && B.zDim == 1)
        return Array3D(xDim + B.xDim);

    return Array3D();
}

Array3D& Array3D::operator+=(const Array3D& B) {
    *this = *this + B;
    return *this;
}

Array3D Array3D::concatAlongZ(const Array3D& A, const Array3D& B) {
    Array3D R(A.xDim, A.yDim, A.zDim + B.zDim);
    for (int i = 0; i < A.xDim; i++)
        for (int j = 0; j < A.yDim; j++)
            for (int k = 0; k < A.zDim; k++)
                R(i, j, k) = A(i, j, k);

    for (int i = 0; i < B.xDim; i++)
        for (int j = 0; j < B.yDim; j++)
            for (int k = 0; k < B.zDim; k++)
                R(i, j, A.zDim + k) = B(i, j, k);

    return R;
}

Array3D Array3D::concatAlongY(const Array3D& A, const Array3D& B) {
    Array3D R(A.xDim, A.yDim + B.yDim, A.zDim);
    for (int i = 0; i < A.xDim; i++)
        for (int j = 0; j < A.yDim; j++)
            for (int k = 0; k < A.zDim; k++)
                R(i, j, k) = A(i, j, k);

    for (int i = 0; i < B.xDim; i++)
        for (int j = 0; j < B.yDim; j++)
            for (int k = 0; k < B.zDim; k++)
                R(i, A.yDim + j, k) = B(i, j, k);

    return R;
}
