#include "matrix.h"
#include <cassert>
#include <string>
#include <iostream>

void test_matrix_addition() {
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);

    A.data[0][0]=1; A.data[0][1]=2;
    A.data[1][0]=3; A.data[1][1]=4;

    B.data[0][0]=5; B.data[0][1]=6;
    B.data[1][0]=7; B.data[1][1]=8;

    Matrix result = matrix_add(A, B);

    assert(result.data[0][0] == 6);
    assert(result.data[0][1] == 8);
    assert(result.data[1][0] == 10);
    assert(result.data[1][1] == 12);

    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
}

void test_invalid_addition() {
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(3, 3);
    try {
        Matrix result = matrix_add(A, B);
        assert(false);
    } catch (const std::exception& e) {
        assert(std::string(e.what()) == "Matrix dimensions mismatch");
    }
    free_matrix(A);
    free_matrix(B);
}

int main() {
    test_matrix_addition();
    test_invalid_addition();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
