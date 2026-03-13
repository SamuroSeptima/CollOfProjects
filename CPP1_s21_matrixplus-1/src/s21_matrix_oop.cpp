#include "s21_matrix_oop.h"

void S21Matrix::AllocateMemory(int rows, int cols) {
  matrix_ = new double* [rows] {};
  for (int i = 0; i < rows; ++i) {
    try {
      matrix_[i] = new double[cols]{};
    } catch (...) {
      for (int j = 0; j < i; ++j) {
        delete[] matrix_[j];
      }
      delete[] matrix_;
      throw;
    }
  }
}

S21Matrix::S21Matrix() noexcept : rows_(0), cols_(0), matrix_(nullptr) {}

S21Matrix::S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  if (rows_ < 0 || cols_ < 0) {
    throw std::invalid_argument("Параметры матрицы должны быть больше 0");
  }
  AllocateMemory(rows_, cols_);
}

S21Matrix::S21Matrix(const S21Matrix& o) : rows_(o.rows_), cols_(o.cols_) {
  AllocateMemory(rows_, cols_);
  for (int rows = 0; rows < rows_; rows++)
    std::memmove(matrix_[rows], o.matrix_[rows], o.cols_ * sizeof(double));
}

S21Matrix::S21Matrix(S21Matrix&& o) noexcept
    : rows_(o.rows_), cols_(o.cols_), matrix_(o.matrix_) {
  o.matrix_ = nullptr;
  o.rows_ = 0;
  o.cols_ = 0;
}

S21Matrix::~S21Matrix() { DeallocateMemory(); }

void S21Matrix::DeallocateMemory() {
  for (int row = 0; row < rows_; row++) {
    delete[] matrix_[row];
    matrix_[row] = nullptr;
  }
  delete[] matrix_;
  matrix_ = nullptr;
  rows_ = 0;
  cols_ = 0;
}

void S21Matrix::operator=(const S21Matrix& o) {
  DeallocateMemory();
  rows_ = o.rows_;
  cols_ = o.cols_;
  AllocateMemory(o.GetRows(), o.GetCols());
  for (int rows = 0; rows < rows_; rows++)
    std::memmove(matrix_[rows], o.matrix_[rows], o.cols_ * sizeof(double));
}

bool S21Matrix::operator==(const S21Matrix& other) const {
  return EqMatrix(other);
}

S21Matrix S21Matrix::operator+(const S21Matrix& other) const {
  S21Matrix buff(*this);
  buff.SumMatrix(other);
  return buff;
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& o) {
  SumMatrix(o);
  return *this;
}

S21Matrix S21Matrix::operator-(const S21Matrix& o) const {
  S21Matrix buff{*this};
  buff.SubMatrix(o);
  return buff;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& o) {
  SubMatrix(o);
  return *this;
}

S21Matrix S21Matrix::operator*(
    double num) const noexcept {  // умножение матрицы на число
  S21Matrix buff{*this};
  buff.MulNumber(num);
  return buff;
}

S21Matrix operator*(
    double num,
    const S21Matrix& o) noexcept {  // умножение числа на матрицу(friend)
  S21Matrix buff = o * num;
  return buff;
}

S21Matrix& S21Matrix::operator*=(double num) {  // *=умножение матрицы на число
  MulNumber(num);
  return *this;
}

S21Matrix S21Matrix::operator*(
    const S21Matrix& o) const {  // перемножение матриц
  S21Matrix buff{*this};
  buff.MulMatrix(o);
  return buff;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& o) {  // *=перемножение матриц
  MulMatrix(o);
  return *this;
}

double& S21Matrix::operator()(int row, int col) const {
  if (row >= rows_ || col >= cols_ || row < 0 || col < 0)
    throw std::out_of_range("Индекс за пределами матрицы");
  return matrix_[row][col];
}

bool S21Matrix::EqMatrix(const S21Matrix& other) const {
  bool isEqual = (rows_ == other.rows_ && cols_ == other.cols_);
  for (int i = 0; i < rows_ && isEqual; i++) {
    for (int j = 0; j < cols_ && isEqual; j++) {
      if (fabs(matrix_[i][j] - other(i, j)) > 1e-7) {
        isEqual = false;
      }
    }
  }
  return isEqual;
}

void S21Matrix::SumMatrix(const S21Matrix& o) {
  if (rows_ != o.GetRows() || cols_ != o.GetCols()) {
    throw std::logic_error("Incorrect matrix size");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] += o(i, j);
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix& o) {
  if (rows_ != o.GetRows() || cols_ != o.GetCols()) {
    throw std::logic_error("Incorrect matrix size");
  }
  for (int rows = 0; rows < rows_; rows++) {
    for (int cols = 0; cols < cols_; cols++) {
      matrix_[rows][cols] -= o.matrix_[rows][cols];
    }
  }
}

void S21Matrix::MulNumber(const double num) noexcept {
  for (int rows = 0; rows < rows_; rows++) {
    for (int cols = 0; cols < cols_; cols++) {
      matrix_[rows][cols] *= num;
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix& o) {
  if (cols_ != o.GetRows()) {
    throw std::logic_error("Incorrect matrix size");
  }

  S21Matrix res(rows_, o.cols_);
  for (int row = 0; row < this->rows_; row++) {
    for (int column = 0; column < o.cols_; column++) {
      for (int k = 0; k < this->cols_; k++) {
        res(row, column) += (*this)(row, k) * o(k, column);
      }
    }
  }
  *this = res;
}

void S21Matrix::Minor(int i, int j, S21Matrix& res) const {
  int shift_m = 0, shift_n = 0;
  for (int m = 0; m < res.rows_; m++) {
    if (m == i) shift_m = 1;
    shift_n = 0;
    for (int n = 0; n < res.cols_; n++) {
      if (n == j) shift_n = 1;
      res(m, n) = matrix_[m + shift_m][n + shift_n];
    }
  }
}

double S21Matrix::Determinant() const {
  if (cols_ != rows_) {
    throw std::logic_error("Incorrect matrix size");
  }

  double result = 0.0;
  if (rows_ == 1) {
    result = matrix_[0][0];
  } else if (rows_ == 2)
    result = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  else {
    int sign = pow(-1, 1 + 1);
    double det = 0.0;
    for (int i = 0; i < rows_; i++) {
      S21Matrix minor(rows_ - 1, cols_ - 1);
      Minor(i, 0, minor);
      det = minor.Determinant();
      result += matrix_[i][0] * sign * det;
      sign = -sign;
    }
  }
  return result;
}

S21Matrix S21Matrix::CalcComplements() {
  if (cols_ != rows_) {
    throw std::logic_error("Incorrect matrix size");
  }

  S21Matrix res(rows_, cols_);
  if (rows_ > 1) {
    double det = 0.0;
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        S21Matrix this_sup(rows_ - 1, cols_ - 1);
        Minor(i, j, this_sup);
        det = this_sup.Determinant();
        res(i, j) = pow(-1, i + 1 + j + 1) * det;
      }
    }
  } else if (rows_ == 1) {
    res(0, 0) = matrix_[0][0];
  }
  return res;
}

S21Matrix S21Matrix::Transpose() {
  S21Matrix Matrix(cols_, rows_);
  for (int row = 0; row < rows_; row++) {
    for (int col = 0; col < cols_; col++) {
      Matrix.matrix_[col][row] = matrix_[row][col];
    }
  }
  return Matrix;
}

S21Matrix S21Matrix::InverseMatrix() {
  double deter = Determinant();
  if (deter == 0) throw std::invalid_argument("Определитель матрицы равен 0");
  S21Matrix ResMat(1, 1);
  if (rows_ != 1) {
    S21Matrix CalcMat = CalcComplements();
    ResMat = CalcMat.Transpose();
    ResMat.MulNumber(1 / deter);
  } else {
    ResMat.matrix_[0][0] = 1 / deter;
  }
  return ResMat;
}

void S21Matrix::Mutator(const int rows, const int cols) {
  if (rows < 1 || cols < 1)
    throw std::invalid_argument("Строка или столбец не может быть меньше 1");
  S21Matrix NewMatrix(rows, cols);
  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {
      if (row < rows_ && col < cols_) {
        NewMatrix.matrix_[row][col] = matrix_[row][col];
      } else {
        NewMatrix.matrix_[row][col] = 0;
      }
    }
  }
  *this = NewMatrix;
}

int S21Matrix::GetRows() const { return rows_; }
int S21Matrix::GetCols() const { return cols_; }

void S21Matrix::FillMatrixStr(const std::string& src) {
  std::istringstream iss(src);
  for (int row = 0; row < rows_; row++) {
    for (int column = 0; column < cols_; column++) {
      iss >> matrix_[row][column];
    }
  }
}