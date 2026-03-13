#ifndef S21_VECTOR_ITERATOR
#define S21_VECTOR_ITERATOR

namespace s21 {
template <class I>
class vector<I>::VectorIterator {
 private:
  iterator_pointer curr_ptr_;

 public:
  VectorIterator();
  VectorIterator(iterator_pointer ptr);

  reference operator*();
  VectorIterator &operator++();
  VectorIterator operator++(int);
  VectorIterator &operator--();
  VectorIterator operator--(int);
  VectorIterator operator+(int n) const;
  VectorIterator operator-(int n) const;
  ptrdiff_t operator-(const VectorIterator &other) const;

  bool operator==(VectorIterator vector_iter) const;
  bool operator!=(VectorIterator vector_iter) const;
};

template <class CI>
class vector<CI>::VectorConstIterator {
 private:
  const_iterator_pointer curr_ptr_;

 public:
  VectorConstIterator();
  VectorConstIterator(const_iterator_pointer ptr);

  const_reference operator*();
  VectorConstIterator &operator++();
  VectorConstIterator &operator--();
  VectorConstIterator operator++(int);
  VectorConstIterator operator--(int);
  VectorConstIterator operator+(int n) const;
  VectorConstIterator operator-(int n) const;
  ptrdiff_t operator-(const VectorConstIterator &other) const;

  bool operator==(VectorConstIterator vector_iter) const;
  bool operator!=(VectorConstIterator vector_iter) const;
};
}  // namespace s21

#include "s21_vector_iterator.tpp"
#endif