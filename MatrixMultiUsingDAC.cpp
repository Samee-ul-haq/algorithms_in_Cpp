//implement matrix multiplication using divide and conquer(stracssen's method) and using naive technigue..
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// Use a type alias for clarity
using matrix = vector<vector<int>>;

// Function to print a matrix
void printMatrix(const matrix& mat) {
    for (const auto& row : mat) {
        for (int val : row) {
            cout << setw(5) << val;
        }
        cout << endl;
    }
    cout << endl;
}

// Function to add two matrices
matrix add(const matrix& A, const matrix& B) {
    int n = A.size();
    matrix C(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return C;
}

// Function to partition a matrix into a sub-matrix
void split(const matrix& original, matrix& sub, int row_start, int col_start) {
    int new_size = sub.size();
    for (int i = 0; i < new_size; ++i) {
        for (int j = 0; j < new_size; ++j) {
            sub[i][j] = original[row_start + i][col_start + j];
        }
    }
}

// Function to join sub-matrices into a larger matrix
void join(matrix& result, const matrix& sub, int row_start, int col_start) {
    int new_size = sub.size();
    for (int i = 0; i < new_size; ++i) {
        for (int j = 0; j < new_size; ++j) {
            result[row_start + i][col_start + j] = sub[i][j];
        }
    }
}

// The main recursive function for matrix multiplication
matrix multiply(const matrix& A, const matrix& B) {
    int n = A.size();
    matrix C(n, vector<int>(n));

    // Base Case: If the matrix is 1x1
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    // Recursive Step
    int new_size = n / 2;

    // Create sub-matrices
    matrix A11(new_size, vector<int>(new_size));
    matrix A12(new_size, vector<int>(new_size));
    matrix A21(new_size, vector<int>(new_size));
    matrix A22(new_size, vector<int>(new_size));
    
    matrix B11(new_size, vector<int>(new_size));
    matrix B12(new_size, vector<int>(new_size));
    matrix B21(new_size, vector<int>(new_size));
    matrix B22(new_size, vector<int>(new_size));

    // 1. Divide: Split matrices A and B into 4 quadrants
    split(A, A11, 0, 0);
    split(A, A12, 0, new_size);
    split(A, A21, new_size, 0);
    split(A, A22, new_size, new_size);

    split(B, B11, 0, 0);
    split(B, B12, 0, new_size);
    split(B, B21, new_size, 0);
    split(B, B22, new_size, new_size);

    // 2. Conquer: Perform 8 recursive multiplications
    matrix P1 = multiply(A11, B11);
    matrix P2 = multiply(A12, B21);
    matrix P3 = multiply(A11, B12);
    matrix P4 = multiply(A12, B22);
    matrix P5 = multiply(A21, B11);
    matrix P6 = multiply(A22, B21);
    matrix P7 = multiply(A21, B12);
    matrix P8 = multiply(A22, B22);

    // 3. Combine: Calculate the quadrants of the result matrix C
    matrix C11 = add(P1, P2);
    matrix C12 = add(P3, P4);
    matrix C21 = add(P5, P6);
    matrix C22 = add(P7, P8);

    // Join the resulting quadrants into the final matrix
    join(C, C11, 0, 0);
    join(C, C12, 0, new_size);
    join(C, C21, new_size, 0);
    join(C, C22, new_size, new_size);
    
    return C;
}


int main() {
    // Example with 4x4 matrices
    matrix A = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 1, 2, 3},
        {4, 5, 6, 7}
    };

    matrix B = {
        {8, 7, 6, 5},
        {4, 3, 2, 1},
        {9, 8, 7, 6},
        {5, 4, 3, 2}
    };
    
    if (A.size() != B.size()) {
        cerr << "Matrices must have the same dimensions." << endl;
        return 1;
    }

    cout << "Matrix A:" << endl;
    printMatrix(A);
    
    cout << "Matrix B:" << endl;
    printMatrix(B);

    matrix C = multiply(A, B);

    cout << "Result of A * B:" << endl;
    printMatrix(C);

    return 0;
}