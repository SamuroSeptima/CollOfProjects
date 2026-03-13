#ifndef S21_VECTOR
#define S21_VECTOR

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

namespace s21 {

template <class T>
class vector {
 public:
  class VectorIterator;
  class VectorConstIterator;

  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;
  using iterator_pointer = T *;
  using const_iterator_pointer = const T *;
  using iterator = s21::vector<value_type>::VectorIterator;
  using const_iterator = s21::vector<value_type>::VectorConstIterator;

  vector();
  vector(size_type n);
  vector(std::initializer_list<value_type> const &items);

  vector(const vector &v);
  vector(vector &&v);
  ~vector();
  vector &operator=(vector &&v);

  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference operator[](size_type pos) const;
  const_reference front() const;
  const_reference back() const;
  iterator_pointer data();

  iterator begin();
  iterator end();
  const_iterator cbegin();
  const_iterator cend();

  bool empty();
  size_type size();
  size_type max_size();
  void reserve(size_type size);
  size_type capacity();
  void shrink_to_fit();

  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void swap(vector &other);

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);
  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  size_t size_;
  size_t capacity_;
  value_type *arr_;
};
}  // namespace s21

#include "s21_vector.tpp"
#include "s21_vector_iterator.h"

#endif