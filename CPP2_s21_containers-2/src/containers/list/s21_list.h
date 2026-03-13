#ifndef S21_LIST
#define S21_LIST

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

namespace s21 {

template <class T>
class list {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;

 private:
  class Node {
   private:
    value_type data;
    Node* next_node;
    Node* prev_node;

   public:
    Node() noexcept;
    explicit Node(const value_type& data_, Node* next_node_ = nullptr,
                  Node* prev_node_ = nullptr) noexcept;
    explicit Node(value_type&& data_, Node* next_node_ = nullptr,
                  Node* prev_node_ = nullptr) noexcept;

    value_type& get_data() noexcept;
    Node* get_next_node() const noexcept;
    Node* get_prev_node() const noexcept;

    void set_data(const value_type& data_) noexcept;
    void set_data(value_type&& data_) noexcept;
    void set_next_node(Node* next_node_) noexcept;
    void set_prev_node(Node* prev_node_) noexcept;
  };

  Node* head;
  Node* tail;

 public:
  class ListIterator {
   protected:
    Node* iterator_node;
    const list<value_type>* iterator_list;

   public:
    ListIterator() noexcept;
    explicit ListIterator(const list<value_type>* iterator_list_) noexcept;
    ListIterator(Node* iterator_node_,
                 const list<value_type>* iterator_list_) noexcept;
    ListIterator(const ListIterator& other) noexcept;
    ListIterator(ListIterator&& other) noexcept;

    Node* get_node() const noexcept;
    const list<value_type>* get_list() const noexcept;

    void set_node(Node* node) noexcept;
    void set_list(const list<value_type>* list) noexcept;

    reference operator*() const;
    ListIterator& operator++() noexcept;
    ListIterator& operator--() noexcept;
    ListIterator operator++(int) noexcept;
    ListIterator operator--(int) noexcept;
    ListIterator& operator=(const ListIterator& other) noexcept;
    ListIterator& operator=(ListIterator&& other) noexcept;

    bool operator==(const ListIterator& other) const noexcept;
    bool operator!=(const ListIterator& other) const noexcept;
  };

  class ListConstIterator : public ListIterator {
   public:
    ListConstIterator() noexcept;
    explicit ListConstIterator(const list<value_type>* iterator_list_) noexcept;
    ListConstIterator(Node* iterator_node_,
                      const list<value_type>* iterator_list_) noexcept;
    ListConstIterator(const ListConstIterator& other) noexcept;
    ListConstIterator(ListConstIterator&& other) noexcept;

    const_reference operator*() const;

    ListConstIterator& operator++() noexcept;
    ListConstIterator& operator--() noexcept;
    ListConstIterator operator++(int) noexcept;
    ListConstIterator operator--(int) noexcept;

    bool operator==(const ListConstIterator& other) const noexcept;
    bool operator!=(const ListConstIterator& other) const noexcept;

    // Удаление приравнения для const итераторов (не наследовать)
    ListConstIterator& operator=(const ListConstIterator&) = delete;
    ListConstIterator& operator=(ListConstIterator&&) = delete;
  };
  using iterator = ListIterator;
  using const_iterator = ListConstIterator;

  list() noexcept;
  explicit list(size_type n);
  list(std::initializer_list<value_type> const& items);
  list(const list& l) noexcept;
  list(list&& l) noexcept;
  ~list() noexcept;

  list& operator=(list& l) noexcept;
  list& operator=(list&& l) noexcept;

  const_reference front() const;
  const_reference back() const;
  iterator begin() noexcept;
  iterator end() noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  bool empty() const noexcept;

  size_type size() const noexcept;
  size_type max_size() const noexcept;

  void clear() noexcept;

  iterator insert(iterator pos, const_reference value);

  void erase(iterator pos) noexcept;
  void delete_node(Node* node) noexcept;

  void push_back(const_reference value);
  void pop_back() noexcept;
  void push_front(const_reference value);
  void pop_front() noexcept;

  void swap(list& other) noexcept;
  void merge(list& other);
  void splice(const_iterator pos, list& other) noexcept;
  void reverse() noexcept;
  void unique();
  void sort();

  template <class... Args>
  iterator insert_many(const_iterator pos, Args&&... args);
  template <class... Args>
  void insert_many_back(Args&&... args);
  template <class... Args>
  void insert_many_front(Args&&... args);

 private:
  Node* get_middle(Node* node);
  Node* merge_sort(Node* node);
  Node* merge_left_right(Node* l, Node* r);
};

}  // namespace s21

#include "s21_list.tpp"

#endif
