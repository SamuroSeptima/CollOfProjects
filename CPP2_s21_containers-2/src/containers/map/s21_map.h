#ifndef S21_MAP
#define S21_MAP

#include "../tree/s21_tree.h"
#include "../vector/s21_vector.h"

namespace s21 {

/**
 * @brief Класс map реализует ассоциативный контейнер, основанный на дереве.
 *
 * Хранит пары "ключ-значение" с уникальными ключами. Предоставляет быстрый
 * доступ к элементам по ключу, а также поддерживает итераторы для обхода
 * элементов.
 */
template <class Key, class T>
class map : public tree<Key, T> {
 public:
  /**
   * @brief Итератор для контейнера map.
   */
  class MapIterator;

  /**
   * @brief Константный итератор для контейнера map.
   */
  class ConstMapIterator;

  using key_type = Key;   ///< Тип ключа.
  using mapped_type = T;  ///< Тип значения.
  using value_type = std::pair<const key_type, mapped_type>;  ///< Тип элемента.
  using reference = value_type &;  ///< Ссылка на элемент.
  using const_reference =
      const value_type &;  ///< Константная ссылка на элемент.
  using iterator = MapIterator;
  using const_iterator = ConstMapIterator;
  using size_type = size_t;

  map() : tree<key_type, mapped_type>(){};
  map(std::initializer_list<value_type> const &items);
  map(const map &other) : tree<key_type, mapped_type>(other){};
  map(map &&other) noexcept : tree<key_type, mapped_type>(std::move(other)){};

  map &operator=(map &&other) noexcept;
  map &operator=(const map &other);

  ~map() = default;

  iterator begin();
  iterator end();

  const_iterator cbegin() const;
  const_iterator cend() const;

  void merge(map &other);

  class MapIterator : public tree<Key, T>::Iterator {
   public:
    friend class map;
    MapIterator() : tree<key_type, mapped_type>::Iterator(){};
    MapIterator(typename tree<key_type, mapped_type>::Node *node,
                typename tree<key_type, mapped_type>::Node *past_node = nullptr)
        : tree<key_type, mapped_type>::Iterator(node, past_node){};
    reference operator*();

   protected:
    mapped_type &return_value();
  };

  class ConstMapIterator : public MapIterator {
   public:
    friend class map;
    ConstMapIterator() : MapIterator(){};
    ConstMapIterator(
        typename tree<key_type, mapped_type>::Node *node,
        typename tree<key_type, mapped_type>::Node *past_node = nullptr)
        : MapIterator(node, past_node){};
    const_reference operator*() const { return MapIterator::operator*(); };
  };

  mapped_type &at(const key_type &key);
  mapped_type &operator[](const key_type &key);

  std::pair<iterator, bool> insert(const value_type &value);
  std::pair<iterator, bool> insert(const key_type &key, const mapped_type &obj);
  std::pair<iterator, bool> insert_or_assign(const key_type &key,
                                             const mapped_type &obj);

  template <class... Args>
  vector<std::pair<iterator, bool>> insert_many(Args &&...args);

  void erase(iterator pos);

 private:
  iterator find(const key_type &key);
};

}  // namespace s21

#include "s21_map.tpp"

#endif
