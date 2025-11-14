#include "Matrix.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    string filename;
    cout << "Enter matrix input file: ";
    cin >> filename;

    Matrix A, B;

    if (!A.readFromFile(filename)) {
        cout << "Failed to read file.\n";
        return 1;
    }

    // The file contains N then the first matrix only.
    // Read second matrix separately using same N.
    B = A; // temporary shape
    for (int i = 0; i < A.getSize(); i++)
        for (int j = 0; j < A.getSize(); j++)
            cin >> B.getData()[i][j];

    cout << "\nMatrix A:\n";
    A.print();

    cout << "\nMatrix B:\n";
    B.print();

    cout << "\nA + B:\n";
    Matrix sum = A + B;
    sum.print();

    cout << "\nA * B:\n";
    Matrix product = A * B;
    product.print();

    cout << "\nMain diagonal sum of A: " << A.mainDiagonalSum() << endl;
    cout << "Secondary diagonal sum of A: " << A.secondaryDiagonalSum() << endl;

    cout << "\nSwap rows of A (default 0 and 1):\n";
    A.swapRows();

    cout << "\nSwap columns of A (default 0 and 1):\n";
    A.swapColumns();

    cout << "\nUpdate A[0][0] to 100:\n";
    A.updateElement();

    return 0;
}
