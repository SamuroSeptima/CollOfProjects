#ifndef S21_SET_H
#define S21_SET_H

#include <initializer_list>
#include <vector>

#include "../tree/s21_tree.h"

namespace s21 {

template <class Key>
class set : public tree<Key, Key> {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename tree<Key, Key>::Iterator;
  using const_iterator = typename tree<Key, Key>::ConstIterator;
  using size_type = size_t;

  /**
   * @brief Конструктор по умолчанию для множества.
   *
   * Создает пустое множество, инициализируя базовый класс tree.
   */
  set() : tree<key_type, key_type>() {}
  set(std::initializer_list<value_type> const& items);

  /**
   * @brief Конструктор копирования для множества.
   *
   * Создает новое множество, копируя элементы из другого множества.
   *
   * @param other Множество, из которого выполняется копирование.
   */
  set(const set& other) : tree<key_type, key_type>(other) {}

  /**
   * @brief Конструктор перемещения для множества.
   *
   * Создает новое множество, перемещая элементы из другого множества.
   */
  set(set&& other) noexcept : tree<key_type, key_type>(std::move(other)) {}

  /**
   * @brief Деструктор множества.
   *
   * Удаляет все элементы множества и освобождает занимаемую ими память.
   * Используется реализация по умолчанию.
   */
  ~set() = default;

  set& operator=(const set& other);
  set& operator=(set&& other) noexcept;

  /**
   * @brief Поиск элемента по ключу в контейнере.
   *
   * Находит элемент с заданным ключом в множестве. Если элемент существует,
   * возвращает итератор на него. Если элемент не найден, возвращает итератор
   * на конец контейнера.
   *
   * @param key Ключ, по которому выполняется поиск.
   * @return Итератор на найденный элемент или на конец контейнера, если элемент
   * не найден.
   */
  iterator find(const key_type& key) {
    return tree<key_type, key_type>::find(key);
  }

  template <class... Args>
  vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};

}  // namespace s21

#include "../vector/s21_vector.h"
#include "s21_set.tpp"

#endif
