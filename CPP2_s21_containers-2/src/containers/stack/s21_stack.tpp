#ifndef S21_STACK_TPP
#define S21_STACK_TPP

namespace s21 {

/**
 * @brief Конструктор узла стека.
 * @param value Значение, которое будет храниться в узле.
 */
template <class value_type>
stack<value_type>::Node::Node(const_reference value)
    : data(value), nextNode(nullptr) {}

/**
 * @brief Конструктор пустого стека.
 */
template <class value_type>
stack<value_type>::stack() : head_(nullptr), size_(0) {}

/**
 * @brief Конструктор стека с инициализацией элементами из списка.
 * @param items Список инициализации.
 */
template <class value_type>
stack<value_type>::stack(std::initializer_list<value_type> const &items)
    : head_(nullptr), size_(0) {
  for (const value_type &item : items) {
    push(item);
  }
}

/**
 * @brief Конструктор копирования.
 * @param s Стек, из которого выполняется копирование.
 */
template <class value_type>
stack<value_type>::stack(const stack &s) : head_(nullptr), size_(0) {
  Node *current = s.head_;
  stack<value_type> temp_stack;
  while (current != nullptr) {
    temp_stack.push(current->data);
    current = current->nextNode;
  }
  while (!temp_stack.empty()) {
    push(temp_stack.top());
    temp_stack.pop();
  }
}

/**
 * @brief Конструктор перемещения.
 * @param s Стек, из которого выполняется перемещение.
 */
template <class value_type>
stack<value_type>::stack(stack &&s) : head_(s.head_), size_(s.size_) {
  s.head_ = nullptr;
  s.size_ = 0;
}

/**
 * @brief Деструктор. Удаляет все элементы из стека.
 */
template <class value_type>
stack<value_type>::~stack() {
  while (!empty()) pop();
}

/**
 * @brief Оператор перемещающего присваивания.
 * @param s Стек, из которого выполняется перемещение.
 * @return Ссылка на текущий объект стека.
 */
template <class value_type>
stack<value_type> stack<value_type>::operator=(stack &&s) {
  while (!empty()) pop();
  head_ = s.head_;
  size_ = s.size_;
  s.head_ = nullptr;
  s.size_ = 0;
  return *this;
}

/**
 * @brief Возвращает верхний элемент стека.
 * @throws std::out_of_range Если стек пустой.
 * @return Ссылка на верхний элемент стека.
 */
template <class value_type>
typename stack<value_type>::const_reference stack<value_type>::top() {
  if (empty()) throw std::out_of_range("Stack is empty");
  return head_->data;
}

/**
 * @brief Проверяет, является ли стек пустым.
 * @return true Если стек пустой, иначе false.
 */
template <class value_type>
bool stack<value_type>::empty() {
  return size_ == 0;
}

/**
 * @brief Возвращает количество элементов в стеке.
 * @return Количество элементов в стеке.
 */
template <class value_type>
typename stack<value_type>::size_type stack<value_type>::size() {
  return size_;
}

/**
 * @brief Добавляет элемент в стек.
 * @param value Значение элемента, который нужно добавить.
 */
template <class value_type>
void stack<value_type>::push(const_reference value) {
  if (head_ == nullptr) {
    head_ = new Node(value);
  } else {
    Node *newNode = new Node(value);
    newNode->nextNode = head_;
    head_ = newNode;
  }
  ++size_;
}

/**
 * @brief Удаляет верхний элемент из стека.
 * @throws std::out_of_range Если стек пустой.
 */
template <class value_type>
void s21::stack<value_type>::pop() {
  if (empty()) throw std::out_of_range("stack is empty");
  Node *temp = head_;
  head_ = head_->nextNode;

  delete temp;
  --size_;
}

/**
 * @brief Обменивает содержимое двух стеков.
 * @param other Другой стек для обмена.
 */
template <class value_type>
void stack<value_type>::swap(stack &other) {
  std::swap(head_, other.head_);
  std::swap(size_, other.size_);
}

/**
 * @brief Добавляет несколько элементов в стек.
 * @param args Перечисление значений, которые нужно добавить.
 */
template <class value_type>
template <class... Args>
void stack<value_type>::insert_many_back(Args &&...args) {
  for (const auto &arg : {args...}) {
    push(arg);
  }
}
}  // namespace s21
#endif
