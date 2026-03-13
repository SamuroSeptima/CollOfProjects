#ifndef S21_MULTISET
#define S21_MULTISET

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

#include "../s21_containers.h"
#include "../vector/s21_vector.h"

namespace s21 {

template <class Key>
class multiset : public set<Key> {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const Key&;
  using iterator = typename tree<Key, Key>::Iterator;
  using const_iterator = typename tree<Key, Key>::ConstIterator;
  using size_type = size_t;

  multiset() : set<key_type>() {}
  multiset(const multiset& other) : set<key_type>(other) {}
  multiset(multiset&& other) noexcept : set<key_type>(std::move(other)) {}

  // Переопределённый конструктор для списка инициализации
  multiset(const std::initializer_list<value_type>& items) {
    for (const auto& item : items) {
      tree<key_type, key_type>::insert_multiset(item);
    }
  }

  multiset& operator=(const multiset& other) {
    set<key_type>::operator=(other);
    return *this;
  }

  multiset& operator=(multiset&& other) noexcept {
    set<key_type>::operator=(std::move(other));
    return *this;
  }

  iterator insert(const value_type& value);
  size_type count(const Key& key);
  std::pair<iterator, iterator> equal_range(const key_type& key);
  iterator lower_bound(const key_type& key);
  iterator upper_bound(const key_type& key);
  template <class... Args>
  vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};

}  // namespace s21

#include "s21_multiset.tpp"

#endif
