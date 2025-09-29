#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <stdexcept>
#include <iomanip>

/**
 * @brief Структура матрицы
 */
typedef struct {
    double** data;
    int rows;
    int cols;
} Matrix;

// Базовые операции
Matrix create_matrix(int rows, int cols);
void free_matrix(Matrix& m);  // передаём по ссылке для обнуления
Matrix matrix_add(const Matrix& a, const Matrix& b);
Matrix matrix_multiply(const Matrix& a, const Matrix& b);
Matrix matrix_transpose(const Matrix& m);

// Вспомогательные функции
void print_matrix(const Matrix& m);
Matrix matrix_from_array(double* data, int rows, int cols);

#endif
