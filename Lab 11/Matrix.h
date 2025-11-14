#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <string>

class Matrix {
private:
    int N;        // matrix dimension
    int** data;   // 2D dynamic array

    void allocate();
    void deallocate();

public:
    Matrix();
    Matrix(int size);
    Matrix(const Matrix& other);        // copy constructor
    Matrix& operator=(const Matrix& other); // copy assignment
    ~Matrix();

    bool readFromFile(const std::string& filename);
    void print() const;

    // operator overloads
    Matrix operator+(const Matrix& rhs) const;
    Matrix operator*(const Matrix& rhs) const;

    // tasks
    int mainDiagonalSum() const;
    int secondaryDiagonalSum() const;

    void swapRows(int r1 = 0, int r2 = 1) const;     // pass-by-value happens in main.cpp
    void swapColumns(int c1 = 0, int c2 = 1) const;
    void updateElement(int r = 0, int c = 0, int val = 100) const;

    int getSize() const { return N; }
    int** getData() const { return data; }
};

#endif
