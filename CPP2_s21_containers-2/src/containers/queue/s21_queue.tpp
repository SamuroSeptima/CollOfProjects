#ifndef S21_QUEUE_CPP
#define S21_QUEUE_CPP

namespace s21 {

/**
 * @brief Конструктор узла очереди.
 * @param value Значение, которое будет храниться в узле.
 */
template <class value_type>
queue<value_type>::Node::Node(const_reference value)
    : data(value), nextNode(nullptr) {}

/**
 * @brief Конструктор пустой очереди.
 */
template <class value_type>
queue<value_type>::queue() {
  head_ = tail_ = nullptr;
  size_ = 0;
}

/**
 * @brief Конструктор очереди с элементами из списка инициализации.
 * @param items Список инициализации.
 */
template <class value_type>
queue<value_type>::queue(std::initializer_list<value_type> const &items)
    : head_(nullptr), tail_(nullptr), size_(0) {
  for (const auto &item : items) {
    push(item);
  }
}

/**
 * @brief Конструктор копирования.
 * @param q Очередь, из которой выполняется копирование.
 */
template <class value_type>
queue<value_type>::queue(const queue &q)
    : head_(nullptr), tail_(nullptr), size_(0) {
  Node *current = q.head_;
  while (current != nullptr) {
    push(current->data);
    current = current->nextNode;
  }
}

/**
 * @brief Конструктор перемещения.
 * @param q Очередь, из которой выполняется перемещение.
 */
template <class value_type>
queue<value_type>::queue(queue &&q)
    : head_(q.head_), tail_(q.tail_), size_(q.size_) {
  q.head_ = nullptr;
  q.tail_ = nullptr;
  q.size_ = 0;
}

/**
 * @brief Деструктор. Удаляет все элементы из очереди.
 */
template <class value_type>
queue<value_type>::~queue() {
  while (!empty()) pop();
}

/**
 * @brief Оператор перемещающего присваивания.
 * @param q Очередь, из которой выполняется перемещение.
 * @return Ссылка на текущий объект очереди.
 */
template <class value_type>
queue<value_type> &queue<value_type>::operator=(queue &&q) {
  while (!empty()) pop();

  head_ = q.head_;
  tail_ = q.tail_;
  size_ = q.size_;
  q.head_ = nullptr;
  q.tail_ = nullptr;
  q.size_ = 0;
  return *this;
}

/**
 * @brief Возвращает значение первого элемента в очереди.
 * @throws std::out_of_range Если очередь пуста.
 * @return Ссылка на первый элемент очереди.
 */
template <class value_type>
typename queue<value_type>::const_reference queue<value_type>::front() const {
  if (empty()) throw std::out_of_range("Queue is empty");
  return head_->data;
}

/**
 * @brief Возвращает значение последнего элемента в очереди.
 * @throws std::out_of_range Если очередь пуста.
 * @return Ссылка на последний элемент очереди.
 */
template <class value_type>
typename queue<value_type>::const_reference queue<value_type>::back() const {
  if (empty()) throw std::out_of_range("Queue is empty");
  return tail_->data;
}

/**
 * @brief Проверяет, является ли очередь пустой.
 * @return true Если очередь пуста, иначе false.
 */
template <class value_type>
bool queue<value_type>::empty() const {
  return (head_ == nullptr && tail_ == nullptr && size_ == 0);
}

/**
 * @brief Возвращает количество элементов в очереди.
 * @return Количество элементов в очереди.
 */
template <class value_type>
typename queue<value_type>::size_type queue<value_type>::size() const {
  size_type t = 0;
  Node *buf = head_;
  while (buf != nullptr) {
    t++;
    buf = buf->nextNode;
  }
  return t;
}

/**
 * @brief Добавляет элемент в конец очереди.
 * @param value Значение элемента, который нужно добавить.
 */
template <class value_type>
void queue<value_type>::push(const_reference value) {
  Node *newNode = new Node(value);
  if (empty()) {
    head_ = newNode;
  } else {
    tail_->nextNode = newNode;
  }
  tail_ = newNode;
  ++size_;
}

/**
 * @brief Удаляет первый элемент из очереди.
 * @throws std::out_of_range Если очередь пуста.
 */
template <class value_type>
void queue<value_type>::pop() {
  if (empty()) throw std::out_of_range("Queue is empty");
  Node *buf = head_;
  head_ = head_->nextNode;
  delete buf;
  --size_;
  if (head_ == nullptr) {
    tail_ = nullptr;
  }
}

/**
 * @brief Обменивает содержимое двух очередей.
 * @param other Другой объект очереди для обмена.
 */
template <class value_type>
void queue<value_type>::swap(queue &other) {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(size_, other.size_);
}

/**
 * @brief Добавляет несколько элементов в конец очереди.
 * @param args Список значений, которые нужно добавить.
 */
template <class value_type>
template <class... Args>
void queue<value_type>::insert_many_back(Args &&...args) {
  for (const auto &arg : {args...}) {
    push(arg);
  }
}
}  // namespace s21

#endif
