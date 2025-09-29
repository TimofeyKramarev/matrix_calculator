#include "matrix.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>

/**
 * @brief Создание новой матрицы с заданными размерами
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Matrix Инициализированная нулями матрица
 * @exception std::invalid_argument если размеры <= 0
 * @exception std::bad_alloc если не удалось выделить память
 */
Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0)
        throw std::invalid_argument("Matrix dimensions must be positive integers");

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = new double*[rows];
    if (!mat.data)
        throw std::bad_alloc();

    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols];
        if (!mat.data[i]) {
            for (int j = 0; j < i; j++)
                delete[] mat.data[j];
            delete[] mat.data;
            throw std::bad_alloc();
        }
        for (int j = 0; j < cols; j++)
            mat.data[i][j] = 0.0;
    }

    return mat;
}

/**
 * @brief Освобождение памяти, занятой матрицей
 * @param m Ссылка на матрицу для освобождения
 */
void free_matrix(Matrix& m) {
    if (!m.data)
        return;
    for (int i = 0; i < m.rows; i++) {
        delete[] m.data[i];
        m.data[i] = nullptr;
    }
    delete[] m.data;
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

/**
 * @brief Сложение двух матриц
 * @param a Первая матрица
 * @param b Вторая матрица
 * @return Matrix Результирующая матрица
 * @exception std::invalid_argument если размеры не совпадают
 */
Matrix matrix_add(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols)
        throw std::invalid_argument("Matrix dimensions mismatch");

    Matrix result = create_matrix(a.rows, a.cols);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            result.data[i][j] = a.data[i][j] + b.data[i][j];
    return result;
}

/**
 * @brief Умножение двух матриц
 * @param a Матрица размером M×N
 * @param b Матрица размером N×K
 * @return Matrix Результирующая матрица M×K
 * @exception std::invalid_argument если cols(a) != rows(b)
 */
Matrix matrix_multiply(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows)
        throw std::invalid_argument("Matrix dimensions mismatch for multiplication");

    Matrix result = create_matrix(a.rows, b.cols);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < b.cols; j++) {
            result.data[i][j] = 0.0;
            for (int k = 0; k < a.cols; k++)
                result.data[i][j] += a.data[i][k] * b.data[k][j];
        }
    return result;
}

/**
 * @brief Транспонирование матрицы
 * @param m Исходная матрица
 * @return Matrix Транспонированная матрица
 */
Matrix matrix_transpose(const Matrix& m) {
    Matrix result = create_matrix(m.cols, m.rows);
    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++)
            result.data[j][i] = m.data[i][j];
    return result;
}

/**
 * @brief Вывод матрицы в консоль
 * @param m Матрица для вывода
 */
void print_matrix(const Matrix& m) {
    if (!m.data || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    const int MAX_ROWS_TO_SHOW = 10;
    const int MAX_COLS_TO_SHOW = 8;
    bool show_summary = (m.rows > MAX_ROWS_TO_SHOW || m.cols > MAX_COLS_TO_SHOW);
    int rows_to_show = show_summary ? MAX_ROWS_TO_SHOW : m.rows;
    int cols_to_show = show_summary ? MAX_COLS_TO_SHOW : m.cols;

    for (int i = 0; i < rows_to_show; i++) {
        if (show_summary && i == MAX_ROWS_TO_SHOW / 2 && m.rows > MAX_ROWS_TO_SHOW) {
            std::cout << "[...";
            for (int j = 0; j < cols_to_show - 2; j++)
                std::cout << "      ";
            std::cout << "...]" << std::endl;
            continue;
        }
        std::cout << "[";
        for (int j = 0; j < cols_to_show; j++) {
            if (show_summary && j == MAX_COLS_TO_SHOW / 2 && m.cols > MAX_COLS_TO_SHOW) {
                std::cout << " ... ";
                continue;
            }
            std::cout << std::setw(6) << m.data[i][j];
            if (j < cols_to_show - 1)
                std::cout << " ";
        }
        std::cout << "]";
        if (show_summary && m.cols > MAX_COLS_TO_SHOW)
            std::cout << " ...";
        std::cout << std::endl;
    }

    if (show_summary && m.rows > MAX_ROWS_TO_SHOW) {
        std::cout << "[...";
        for (int j = 0; j < std::min(cols_to_show, m.cols); j++)
            std::cout << " ... ";
        std::cout << "...]" << std::endl;
    }

    if (show_summary)
        std::cout << "Matrix " << m.rows << "×" << m.cols
                  << " (showing first " << rows_to_show << "×" << cols_to_show << ")" 
                  << std::endl;
}

/**
 * @brief Создание матрицы из одномерного массива
 * @param data Указатель на массив
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Matrix Новая матрица
 */
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix result = create_matrix(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[i][j] = data[i * cols + j];
    return result;
}

