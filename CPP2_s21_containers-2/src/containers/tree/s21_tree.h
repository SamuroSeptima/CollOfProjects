#ifndef S21_TREE
#define S21_TREE

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

namespace s21 {

/**
 * @brief Реализация сбалансированного АВЛ-дерева
 *
 * Класс реализует АВЛ-дерево с автоматической балансировкой.
 * АВЛ-дерево - это BST (Binary Search Tree), которое автоматически поддерживает
 * свою сбалансированность путём выполнения операций поворота при вставке или
 * удалении узлов.
 *
 * Основные характеристики:
 * - Автоматическая балансировка для поддержания O(log n) сложности операций
 * - Поддержка итераторов для удобного обхода дерева
 * - Возможность вставки как уникальных ключей, так и дубликатов
 *
 * @tparam Key Тип ключа узла (должен поддерживать операции сравнения)
 * @tparam Value Тип значения, хранящегося в узле
 */
template <class Key, class Value>
class tree {
 protected:
  struct Node;  // Предварительное объявление структуры узла

 public:
  class Iterator;
  class ConstIterator;

  // Определение псевдонимов типов для удобства использования и поддержки
  // STL-совместимости
  using key_type = Key;
  using value_type = Value;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = Iterator;
  using const_iterator = ConstIterator;
  using size_type = size_t;
  /**
   * @brief Итератор для обхода дерева
   *
   * Реализует двунаправленный итератор, который позволяет:
   * - Перемещаться по дереву в обоих направлениях (++ и --)
   * - Получать доступ к значениям узлов
   * - Производить модификацию значений через разыменование
   *
   * Итератор выполняет обход дерева в порядке возрастания ключей (in-order
   * traversal), что гарантирует упорядоченный доступ к элементам.
   */
  class Iterator {
   public:
    Iterator();
    Iterator(Node* node, Node* past_node = nullptr);

    iterator& operator++();
    iterator operator++(int);
    iterator& operator--();
    iterator operator--(int);

    reference operator*();

    bool operator==(const iterator& it) const;
    bool operator!=(const iterator& it) const;

    friend class tree<key_type, value_type>;

   protected:
    Node* iter_node_;
    Node* iter_past_node_;

    Node* move_forward(Node* node);
    Node* move_back(Node* node);
  };

  class ConstIterator : public Iterator {
   public:
    ConstIterator() : Iterator(){};
    const_reference operator*() const { return Iterator::operator*(); };
  };

  tree();
  tree(const tree& other);
  tree(tree&& other);
  ~tree();

  tree& operator=(tree&& other);
  tree& operator=(const tree& other);
  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();
  void clear();
  std::pair<iterator, bool> insert(const key_type& key);
  iterator insert_multiset(const value_type& value);
  void erase(iterator pos);
  void swap(tree& other);
  void merge(tree& other);
  bool contains(const key_type& key);

 protected:
  iterator find(const key_type& key);

  /**
   * @brief Узел дерева
   *
   * Хранит:
   * - Ключ и значение узла
   * - Указатели на левого и правого потомка
   * - Указатель на родителя
   * - Высоту поддерева для балансировки
   */
  struct Node {
    Node(key_type key, value_type value);
    Node(key_type key, value_type value, Node* parent);

    key_type key_;
    value_type value_;
    Node* left_ = nullptr;
    Node* right_ = nullptr;
    Node* parent_ = nullptr;
    int height_ = 0;
    friend class tree<Key, value_type>;
  };

  Node* root_;

  void free_node(Node* node);
  Node* copy_tree(Node* node, Node* parent);
  void swap_value(Node* a, Node* b);
  void right_rotate(Node* node);
  void left_rotate(Node* node);
  void balance(Node* node);
  int get_balance(Node* node);
  int get_height(Node* node);

  void set_height(Node* node);

  static Node* get_min(Node* node);
  static Node* get_max(Node* node);

  bool recursive_insert(Node* node, const key_type& key, value_type value);
  iterator recursive_insert_multiset(Node* node, key_type& key, Value value);
  Node* recursive_delete(Node* node, key_type key);
  size_t recursive_size(Node* node);
  Node* recursive_find(Node* node, const key_type& key);
};

}  // namespace s21

#include "s21_tree.tpp"
#endif