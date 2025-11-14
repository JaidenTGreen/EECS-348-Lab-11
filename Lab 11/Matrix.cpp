#include "Matrix.h"
#include <fstream>
#include <iomanip>

Matrix::Matrix() {
    N = 0;
    data = nullptr;
}

Matrix::Matrix(int size) {
    N = size;
    allocate();
}

Matrix::Matrix(const Matrix& other) {
    N = other.N;
    allocate();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            data[i][j] = other.data[i][j];
}

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        deallocate();
        N = other.N;
        allocate();
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                data[i][j] = other.data[i][j];
    }
    return *this;
}

Matrix::~Matrix() {
    deallocate();
}

void Matrix::allocate() {
    data = new int*[N];
    for (int i = 0; i < N; i++) {
        data[i] = new int[N];
    }
}

void Matrix::deallocate() {
    if (data != nullptr) {
        for (int i = 0; i < N; i++)
            delete[] data[i];
        delete[] data;
    }
    data = nullptr;
}

bool Matrix::readFromFile(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Error opening file.\n";
        return false;
    }

    fin >> N;
    allocate();

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            fin >> data[i][j];

    return true;
}

void Matrix::print() const {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cout << std::setw(4) << data[i][j];
        }
        std::cout << "\n";
    }
}

// ---------- OPERATOR + ----------
Matrix Matrix::operator+(const Matrix& rhs) const {
    Matrix result(N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            result.data[i][j] = data[i][j] + rhs.data[i][j];
    return result;
}

// ---------- OPERATOR * ----------
Matrix Matrix::operator*(const Matrix& rhs) const {
    Matrix result(N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < N; k++)
                result.data[i][j] += data[i][k] * rhs.data[k][j];
        }
    return result;
}

// ------ DIAGONAL SUMS ------
int Matrix::mainDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < N; i++)
        sum += data[i][i];
    return sum;
}

int Matrix::secondaryDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < N; i++)
        sum += data[i][N - 1 - i];
    return sum;
}

// ------ SWAP ROWS -------
void Matrix::swapRows(int r1, int r2) const {
    if (r1 < 0 || r1 >= N || r2 < 0 || r2 >= N)
        return;

    Matrix copy = *this;
    for (int j = 0; j < N; j++)
        std::swap(copy.data[r1][j], copy.data[r2][j]);

    copy.print();
}

// ------ SWAP COLUMNS -------
void Matrix::swapColumns(int c1, int c2) const {
    if (c1 < 0 || c1 >= N || c2 < 0 || c2 >= N)
        return;

    Matrix copy = *this;
    for (int i = 0; i < N; i++)
        std::swap(copy.data[i][c1], copy.data[i][c2]);

    copy.print();
}

// ------ UPDATE ELEMENT -------
void Matrix::updateElement(int r, int c, int val) const {
    if (r < 0 || r >= N || c < 0 || c >= N)
        return;

    Matrix copy = *this;
    copy.data[r][c] = val;

    copy.print();
}
