#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

#define ACCURACY 1e-7
#define SUCCESS 1
#define FAILURE 0

class S21Matrix {
 private:
  int rows_, cols_;
  double** matrix_;

 public:
  // Конструкторы
  S21Matrix() noexcept;  // Стандартый конструктор
  explicit S21Matrix(int rows, int cols);  // Параметризованный конструктор
  S21Matrix(const S21Matrix& o);  // Конструктор копирования
  S21Matrix(S21Matrix&& other) noexcept;  // Конструктор перемещения
  ~S21Matrix() noexcept;                  // Деструктор

  // Перегрузки
  void operator=(const S21Matrix& o);
  bool operator==(const S21Matrix& other) const;
  double& operator()(int row, int col) const;
  S21Matrix& operator+=(const S21Matrix& o);
  S21Matrix operator+(const S21Matrix& o) const;
  S21Matrix& operator-=(const S21Matrix& o);
  S21Matrix operator-(const S21Matrix& o) const;  //+

  S21Matrix operator*(double num) const noexcept;  // умножение матрицы на число
  friend S21Matrix operator*(
      double num,
      const S21Matrix& o) noexcept;  // умножение числа на матрицу(friend)
  S21Matrix& operator*=(double num);  // умножение матрицы на число
  S21Matrix operator*(const S21Matrix& o) const;  // перемножение матриц
  S21Matrix& operator*=(const S21Matrix& o);  // *= перемножение матрицы

  // Методы
  bool EqMatrix(const S21Matrix& other) const;
  void SumMatrix(const S21Matrix& o);
  void SubMatrix(const S21Matrix& o);
  void MulNumber(const double num) noexcept;
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose();
  double Determinant() const;
  S21Matrix CalcComplements();
  S21Matrix InverseMatrix();

  // Аксессоры и мутатор
  int GetRows() const;
  int GetCols() const;
  void Mutator(const int rows, const int cols);

  //Другое
  void AllocateMemory(int rows, int cols);
  void DeallocateMemory();
  void Minor(int i, int j, S21Matrix& res) const;
  void FillMatrixStr(const std::string& src);
};

#endif