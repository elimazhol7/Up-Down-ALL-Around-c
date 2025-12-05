#ifndef ARRAY3D_H
#define ARRAY3D_H

#include <iostream>
#include <vector>

class Array3D {
private:
    int xDim, yDim, zDim;
    std::vector<int> data;

    int index(int i, int j, int k) const;

public:
    Array3D();
    Array3D(int X);
    Array3D(int X, int Y);
    Array3D(int X, int Y, int Z);

    int dimX() const;
    int dimY() const;
    int dimZ() const;
    bool is0D() const;

    int& operator()(int i, int j, int k);
    const int& operator()(int i, int j, int k) const;

    Array3D operator()(int i, int j) const;
    Array3D operator()(int i) const;

    friend std::ostream& operator<<(std::ostream& os, const Array3D& A);
    friend std::istream& operator>>(std::istream& is, Array3D& A);

    Array3D transpose() const;

    Array3D operator+(const Array3D& B) const;
    Array3D& operator+=(const Array3D& B);

private:
    static Array3D concatAlongZ(const Array3D& A, const Array3D& B);
    static Array3D concatAlongY(const Array3D& A, const Array3D& B);
};

#endif
