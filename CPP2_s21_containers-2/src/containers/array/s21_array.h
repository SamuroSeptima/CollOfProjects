// s21_array.h
#ifndef S21_ARRAY
#define S21_ARRAY

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

namespace s21 {

/**
 * @brief Шаблонный класс, реализующий контейнер фиксированного размера (массив)
 * @tparam T Тип элементов, хранящихся в массиве
 * @tparam N Размер массива (количество элементов)
 */
template <typename T, std::size_t N>
class array {
 public:
  // Псевдонимы типов для совместимости с STL
  using value_type = T;   ///< Тип элементов массива
  using reference = T &;  ///< Ссылка на тип элемента
  using const_reference = const T &;  ///< Константная ссылка на тип элемента
  using iterator = T *;  ///< Указатель на тип элемента (итератор)
  using const_iterator = const T *;  ///< Константный указатель на тип элемента
  using size_type = size_t;  ///< Тип размера

  // Конструкторы и деструктор

  array();
  array(std::initializer_list<value_type> const &items);
  array(const array &a);
  array(array &&a) noexcept;
  ~array() = default;

  // Методы для работы с итераторами

  iterator begin();
  iterator end();
  const_iterator cbegin(void) const;
  const_iterator cend(void) const;

  reference at(size_type pos);
  const_reference at(size_type pos) const;

  reference front();
  reference back();
  const_reference front() const;
  const_reference back() const;

  bool empty();
  size_type size();
  size_type max_size();

  void swap(array &a);

  void fill(const_reference value);

  array &operator=(const array &a);
  array &operator=(array &&a) noexcept;

  reference operator[](size_type pos);
  const_reference operator[](size_type pos) const;

 private:
  value_type elements_[N] = {};  ///< Массив элементов фиксированного размера
  size_type size_ = N;  ///< Размер массива (всегда N)
};

}  // namespace s21

#include "s21_array.tpp"

#endif
