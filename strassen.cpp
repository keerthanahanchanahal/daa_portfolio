
#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cmath>
using namespace std;
using namespace chrono;

using Matrix = vector<vector<long long>>;

Matrix conventionalMultiply(const Matrix& A, const Matrix& B, int n) {
    Matrix C(n, vector<long long>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

Matrix addMatrix(const Matrix& A, const Matrix& B, int n) {
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix subtractMatrix(const Matrix& A, const Matrix& B, int n) {
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

Matrix strassenMultiply(const Matrix& A, const Matrix& B, int n) {
    if (n <= 2)
        return conventionalMultiply(A, B, n);

    int k = n / 2;

    Matrix A11(k, vector<long long>(k)), A12 = A11;
    Matrix A21 = A11, A22 = A11;
    Matrix B11 = A11, B12 = A11;
    Matrix B21 = A11, B22 = A11;

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    Matrix M1 = strassenMultiply(addMatrix(A11, A22, k),
                                  addMatrix(B11, B22, k), k);

    Matrix M2 = strassenMultiply(addMatrix(A21, A22, k), B11, k);

    Matrix M3 = strassenMultiply(A11,
                                  subtractMatrix(B12, B22, k), k);

    Matrix M4 = strassenMultiply(A22,
                                  subtractMatrix(B21, B11, k), k);

    Matrix M5 = strassenMultiply(addMatrix(A11, A12, k), B22, k);

    Matrix M6 = strassenMultiply(subtractMatrix(A21, A11, k),
                                  addMatrix(B11, B12, k), k);

    Matrix M7 = strassenMultiply(subtractMatrix(A12, A22, k),
                                  addMatrix(B21, B22, k), k);

    Matrix C11 = addMatrix(subtractMatrix(addMatrix(M1, M4, k), M5, k), M7, k);
    Matrix C12 = addMatrix(M3, M5, k);
    Matrix C21 = addMatrix(M2, M4, k);
    Matrix C22 = addMatrix(addMatrix(subtractMatrix(M1, M2, k), M3, k), M6, k);

    Matrix C(n, vector<long long>(n));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }

    return C;
}

void displayMatrix(const Matrix& A, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << setw(6) << A[i][j];
        cout << '\n';
    }
}

int main() {
    int n;

    cout << "STRASSEN'S MATRIX MULTIPLICATION\n";
    cout << "Enter matrix size (power of 2): ";
    cin >> n;

    if (n < 2 || (n & (n - 1)) != 0) {
        cout << "Please enter a power of 2 greater than or equal to 2.\n";
        return 0;
    }

    Matrix A(n, vector<long long>(n));
    Matrix B(n, vector<long long>(n));

    cout << "\nEnter elements of Matrix A:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> A[i][j];

    cout << "\nEnter elements of Matrix B:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> B[i][j];

    auto start1 = high_resolution_clock::now();
    Matrix C1 = conventionalMultiply(A, B, n);
    auto end1 = high_resolution_clock::now();

    auto start2 = high_resolution_clock::now();
    Matrix C2 = strassenMultiply(A, B, n);
    auto end2 = high_resolution_clock::now();

    double time1 = duration<double, micro>(end1 - start1).count();
    double time2 = duration<double, micro>(end2 - start2).count();

    cout << "\nConventional Multiplication Result:\n";
    displayMatrix(C1, n);

    cout << "\nStrassen's Multiplication Result:\n";
    displayMatrix(C2, n);

    cout << "\nExecution Time Comparison:\n";
    cout << fixed << setprecision(3);
    cout << "Conventional: " << time1 << " microseconds\n";
    cout << "Strassen's:   " << time2 << " microseconds\n";

    if (C1 == C2)
        cout << "\nBoth algorithms produced identical results.\n";
    else
        cout << "\nResults do not match.\n";

    return 0;
}
