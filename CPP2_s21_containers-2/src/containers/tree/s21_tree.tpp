namespace s21 {

/**
 * @brief Конструктор по умолчанию инициализирует корень дерева как nullptr.
 */
template <class key_type, class value_type>
tree<key_type, value_type>::tree() : root_(nullptr) {}

/**
 * @brief Конструктор копирования. Создает новое дерево, копируя узлы из другого
 * дерева.
 */
template <class key_type, class value_type>
tree<key_type, value_type>::tree(const tree &other) {
  root_ = copy_tree(other.root_, nullptr);
}

/**
 * @brief Конструктор перемещения. Передает владение ресурсами от другого
 * дерева.
 */
template <class key_type, class value_type>
tree<key_type, value_type>::tree(tree &&other) {
  root_ = other.root_;
  other.root_ = nullptr;
}

/**
 * @brief Деструктор. Очищает дерево, удаляя все узлы.
 */
template <class key_type, class value_type>
tree<key_type, value_type>::~tree() {
  clear();
}

/**
 * @brief Оператор присваивания перемещения. Передает ресурсы от другого дерева
 * текущему объекту.
 * @return Ссылка на текущий объект дерева
 */
template <class key_type, class value_type>
tree<key_type, value_type> &tree<key_type, value_type>::operator=(
    tree &&other) {
  if (this != &other) {  // Проверяем присваивание самому себе
    root_ = other.root_;
    other.root_ = nullptr;
  }
  return *this;
}

/**
 * @brief Оператор копирующего присваивания. Создает копию дерева.
 * @return Ссылка на текущий объект дерева
 */
template <class key_type, class value_type>
tree<key_type, value_type> &tree<key_type, value_type>::operator=(
    const tree &other) {
  if (this != &other) {
    tree temp(other);  // Создаем временное дерево через конструктор копирования
    free_node(root_);  // Очищаем текущий корень
    *this = std::move(temp);  // Перемещаем временное дерево
  }
  return *this;
}

/**
 * @brief Возвращает итератор на первый элемент (минимальный узел дерева).
 * @return Итератор на первый элемент дерева
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator
tree<key_type, value_type>::begin() {
  return tree::Iterator(get_min(root_));
}

/**
 * @brief Возвращает итератор на элемент после последнего (null).
 * @return Итератор на past-the-end элемент дерева
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator
tree<key_type, value_type>::end() {
  if (root_ == nullptr)
    return begin();  // Если дерево пустое, возвращаем begin()
  Node *last_node = get_max(root_);  // Получаем максимальный узел
  Iterator test(nullptr, last_node);  // Создаем итератор на past-the-end
  return test;
}

/**
 * @brief Проверяет, пусто ли дерево.
 * @return true, если дерево пустое, false в противном случае
 */
template <class key_type, class value_type>
bool tree<key_type, value_type>::empty() {
  return root_ == nullptr;
}

/**
 * @brief Возвращает количество узлов в дереве (рекурсивный расчет).
 * @return Количество узлов в дереве
 */
template <class key_type, class value_type>
size_t tree<key_type, value_type>::size() {
  return recursive_size(root_);
}

/**
 * @brief Возвращает максимально возможное количество узлов (ограничено
 * архитектурой).
 * @return Максимальное количество узлов
 */
template <class key_type, class value_type>
size_t tree<key_type, value_type>::max_size() {
  return std::numeric_limits<size_type>::max() /
         sizeof(typename tree<key_type, value_type>::Node);
}

/**
 * @brief Очищает дерево, удаляя все узлы.
 */
template <class key_type, class value_type>
void tree<key_type, value_type>::clear() {
  if (root_ != nullptr) free_node(root_);
  root_ = nullptr;
}

/**
 * @brief Вставка уникального ключа в дерево.
 * @param key Ключ для вставки
 * @return Пара: итератор на вставленный элемент и флаг успешности вставки
 */
template <class key_type, class value_type>
std::pair<typename tree<key_type, value_type>::Iterator, bool>
tree<key_type, value_type>::insert(const key_type &key) {
  std::pair<Iterator, bool> return_value;
  if (root_ == nullptr) {  // Если дерево пустое, создаем корневой узел
    root_ = new Node(key, key);
    return_value.first = Iterator(root_);
    return_value.second = true;
  } else {  // Иначе вставляем рекурсивно
    bool check_insert = recursive_insert(root_, key, key);
    return_value.first = find(key);
    return_value.second = check_insert;
  }
  return return_value;
}

/**
 * @brief Вставка в дерево, допускающая дублирование ключей.
 * @param value Значение для вставки
 * @return Итератор на вставленный элемент
 */
template <class key_type, class value_type>
typename s21::tree<key_type, value_type>::iterator
s21::tree<key_type, value_type>::insert_multiset(const value_type &value) {
  value_type value_ = value;
  iterator return_value;
  if (root_ == nullptr) {  // Если дерево пустое
    root_ = new Node(value, value);
    return_value = Iterator(root_);
  } else {  // Рекурсивная вставка с дублированием
    return_value = recursive_insert_multiset(root_, value_, value_);
  }
  return return_value;
}

/**
 * @brief Удаляет элемент из дерева, указанный итератором.
 * @param pos Итератор на элемент, который нужно удалить
 */
template <class key_type, class value_type>
void tree<key_type, value_type>::erase(iterator pos) {
  if (root_ == nullptr || pos.iter_node_ == nullptr)
    return;  // Если дерево или узел пустые
  root_ = recursive_delete(root_, *pos);  // Рекурсивное удаление узла
}

/**
 * @brief Меняет местами два дерева.
 * @param other Дерево для обмена
 */
template <class key_type, class value_type>
void tree<key_type, value_type>::swap(tree &other) {
  std::swap(root_, other.root_);
}

/**
 * @brief Объединяет два дерева.
 * @param other Дерево для объединения
 */
template <class key_type, class value_type>
void tree<key_type, value_type>::merge(tree &other) {
  tree const_tree(other);  // Создаем копию другого дерева
  Iterator const_it = const_tree.begin();
  for (; const_it != const_tree.end(); ++const_it) {
    std::pair<Iterator, bool> pr = insert(*const_it);  // Вставляем элементы
    if (pr.second)
      other.erase(pr.first);  // Если вставка успешна, удаляем из другого дерева
  }
}

/**
 * @brief Поиск элемента по ключу.
 * @param key Ключ для поиска
 * @return Итератор на найденный элемент
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::iterator tree<key_type, value_type>::find(
    const key_type &key) {
  Node *exact_node = recursive_find(root_, key);
  return Iterator(exact_node);
}

/**
 * @brief Проверяет наличие элемента по ключу.
 * @param key Ключ для поиска
 * @return true, если элемент найден, false в противном случае
 */
template <class key_type, class value_type>
bool tree<key_type, value_type>::contains(const key_type &key) {
  Node *contain_node = recursive_find(root_, key);
  return !(contain_node == nullptr);
}

/**
 * @brief Итератор. Переход к следующему узлу (in-order обход).
 * @param node Текущий узел
 * @return Узел, на который переходит итератор
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *
tree<key_type, value_type>::Iterator::move_forward(tree::Node *node) {
  if (node->right_ != nullptr) {
    return get_min(node->right_);
  }
  Node *parent = node->parent_;
  while (parent != nullptr && node == parent->right_) {
    node = parent;
    parent = parent->parent_;
  }
  return parent;
}

/**
 * @brief Итератор. Переход к предыдущему узлу.
 * @param node Текущий узел
 * @return Узел, на который переходит итератор
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *
tree<key_type, value_type>::Iterator::move_back(tree::Node *node) {
  if (node->left_ != nullptr) {
    return get_max(node->left_);
  }
  Node *parent = node->parent_;
  while (parent != nullptr && node == parent->left_) {
    node = parent;
    parent = node->parent_;
  }
  return parent;
}

/**
 * @brief Конструктор по умолчанию для итератора.
 */
template <class key_type, class value_type>
tree<key_type, value_type>::Iterator::Iterator()
    : iter_node_(nullptr), iter_past_node_(nullptr) {}

/**
 * @brief Конструктор итератора с начальным узлом.
 * @param node Начальный узел
 * @param past_node Узел, который будет использован как past-the-end
 */
template <class key_type, class value_type>
tree<key_type, value_type>::Iterator::Iterator(tree::Node *node,
                                               tree::Node *past_node)
    : iter_node_(node), iter_past_node_(past_node) {}

/**
 * @brief Оператор префиксного инкремента для итератора.
 * @return Ссылка на текущий итератор
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator &
tree<key_type, value_type>::Iterator::operator++() {
  Node *tmp;
  if (iter_node_ != nullptr) {
    tmp = get_max(iter_node_);
  }
  iter_node_ = move_forward(iter_node_);
  if (iter_node_ == nullptr) {
    iter_past_node_ = tmp;
  }
  return *this;
}

/**
 * @brief Оператор постфиксного инкремента для итератора.
 * @return Копия итератора до инкремента
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator
tree<key_type, value_type>::Iterator::operator++(int) {
  Iterator temp = *this;
  operator++();
  return temp;
}

/**
 * @brief Оператор префиксного декремента для итератора.
 * @return Ссылка на текущий итератор
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator &
tree<key_type, value_type>::Iterator::operator--() {
  if (iter_node_ == nullptr && iter_past_node_ != nullptr) {
    *this = iter_past_node_;
    return *this;
  }
  iter_node_ = move_back(iter_node_);
  return *this;
}

/**
 * @brief Оператор постфиксного декремента для итератора.
 * @return Копия итератора до декремента
 */
template <class key_type, class value_type>
typename tree<key_type, value_type>::Iterator
tree<key_type, value_type>::Iterator::operator--(int) {
  Iterator temp = *this;
  operator--();
  return temp;
}

/**
 * @brief Оператор разыменования: возвращает ссылку на значение текущего узла.
 * @return Ссылка на значение текущего узла
 */
template <class key_type, class value_type>
value_type &tree<key_type, value_type>::Iterator::operator*() {
  if (iter_node_ == nullptr) {
    static value_type fake_value{};  // Фиктивное значение для защиты от ошибок.
    return fake_value;
  }
  return iter_node_->value_;  // Возвращает значение текущего узла.
}

/**
 * @brief Оператор сравнения: проверяет, указывают ли два итератора на один и
 * тот же узел.
 * @param it Итератор для сравнения
 * @return true, если итераторы равны, иначе false
 */
template <class key_type, class value_type>
bool tree<key_type, value_type>::Iterator::operator==(
    const tree::Iterator &it) const {
  return iter_node_ == it.iter_node_;
}

/**
 * @brief Оператор сравнения: проверяет, указывают ли два итератора на разные
 * узлы.
 * @param it Итератор для сравнения
 * @return true, если итераторы разные, иначе false
 */
template <class key_type, class value_type>
bool tree<key_type, value_type>::Iterator::operator!=(
    const tree::Iterator &it) const {
  return iter_node_ != it.iter_node_;
}

template <class key_type, class value_type>
tree<key_type, value_type>::Node::Node(key_type key, value_type value)
    : key_(key), value_(value) {
  /**
   * @brief Конструктор узла: инициализирует ключ и значение.
   * @details Остальные указатели (left_, right_, parent_) остаются nullptr.
   */
}

template <class key_type, class value_type>
tree<key_type, value_type>::Node::Node(key_type key, value_type value,
                                       Node *node)
    : key_(key), value_(value), parent_(node) {
  /**
   * @brief Конструктор узла с указанием родительского узла.
   * @details Поля left_ и right_ остаются nullptr.
   */
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *
tree<key_type, value_type>::copy_tree(tree::Node *node, tree::Node *parent) {
  /**
   * @brief Рекурсивное копирование дерева.
   * @details Создаётся новый узел, идентичный текущему, и рекурсивно копируются
   * левое и правое поддеревья с обновлением родительского указателя.
   */
  if (node == nullptr) return nullptr;
  Node *new_node = new Node(node->key_, node->value_, parent);
  new_node->left_ = copy_tree(node->left_, new_node);
  new_node->right_ = copy_tree(node->right_, new_node);
  return new_node;
}

template <class key_type, class value_type>
void tree<key_type, value_type>::free_node(Node *node) {
  /**
   * @brief Рекурсивное удаление узлов дерева.
   * @details Рекурсивно освобождаются левое и правое поддеревья, затем текущий
   * узел.
   */
  if (node == nullptr) return;
  free_node(node->left_);
  free_node(node->right_);
  delete node;
}

template <class key_type, class value_type>
int tree<key_type, value_type>::get_height(tree::Node *node) {
  /**
   * @brief Получение высоты узла.
   * @details Возвращает -1, если узел пустой, иначе возвращает высоту узла.
   */
  return node == nullptr ? -1 : node->height_;
}

template <class key_type, class value_type>
int tree<key_type, value_type>::get_balance(tree::Node *node) {
  /**
   * @brief Вычисление баланса узла.
   * @details Разность высот правого и левого поддеревьев.
   */
  return node == nullptr ? 0
                         : get_height(node->right_) - get_height(node->left_);
}

template <class key_type, class value_type>
void tree<key_type, value_type>::set_height(tree::Node *node) {
  /**
   * @brief Установка высоты узла.
   * @details Высота узла вычисляется как максимальная высота дочерних узлов
   * + 1.
   */
  node->height_ =
      std::max(get_height(node->left_), get_height(node->right_)) + 1;
}

template <class key_type, class value_type>
void tree<key_type, value_type>::swap_value(tree::Node *a, tree::Node *b) {
  /**
   * @brief Обмен значениями (ключи и данные) между двумя узлами.
   */
  std::swap(a->key_, b->key_);
  std::swap(a->value_, b->value_);
}

template <class key_type, class value_type>
void tree<key_type, value_type>::right_rotate(tree::Node *node) {
  /**
   * @brief Правый поворот.
   * @details Устанавливает левый потомок текущего узла как новый корень
   * поддерева, выполняя нужные обновления указателей и высоты.
   */
  Node *new_left = node->left_->left_;
  Node *new_right_right = node->right_;
  Node *new_right_left = node->left_->right_;

  swap_value(node, node->left_);
  node->right_ = node->left_;
  node->left_ = new_left;

  if (node->left_) {
    node->left_->parent_ = node;
  }

  node->right_->left_ = new_right_left;
  if (node->right_->left_) {
    node->right_->left_->parent_ = node->right_;
  }

  node->right_->right_ = new_right_right;
  if (node->right_->right_) {
    node->right_->right_->parent_ = node->right_;
  }

  set_height(node->right_);
  set_height(node);
}

template <class key_type, class value_type>
void tree<key_type, value_type>::left_rotate(tree::Node *node) {
  /**
   * @brief Левый поворот.
   * @details Устанавливает правый потомок текущего узла как новый корень
   * поддерева, выполняя нужные обновления указателей и высоты.
   */
  Node *new_right = node->right_->right_;
  Node *new_left_left = node->left_;
  Node *new_left_right = node->right_->left_;

  swap_value(node, node->right_);
  node->left_ = node->right_;
  node->right_ = new_right;

  if (node->right_) {
    node->right_->parent_ = node;
  }

  node->left_->right_ = new_left_right;
  if (node->left_->right_) {
    node->left_->right_->parent_ = node->left_;
  }

  node->left_->left_ = new_left_left;
  if (node->left_->left_) {
    node->left_->left_->parent_ = node->left_;
  }

  set_height(node->left_);
  set_height(node);
}

template <class key_type, class value_type>
void tree<key_type, value_type>::balance(Node *node) {
  /**
   * @brief Балансировка узла.
   * @details Если баланс узла выходит за пределы [-1, 1], выполняются повороты.
   */
  int balance = get_balance(node);
  if (balance == -2) {
    if (get_balance(node->left_) == 1) left_rotate(node->left_);
    right_rotate(node);
  } else if (balance == 2) {
    if (get_balance(node->right_) == -1) right_rotate(node->right_);
    left_rotate(node);
  }
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *tree<key_type, value_type>::get_min(
    tree::Node *node) {
  /**
   * @brief Рекурсивный поиск минимального узла в дереве.
   * @details Возвращает узел с минимальным ключом.
   */
  if (node == nullptr) return nullptr;
  if (node->left_ == nullptr) return node;
  return get_min(node->left_);
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *tree<key_type, value_type>::get_max(
    tree::Node *node) {
  /**
   * @brief Рекурсивный поиск максимального узла в дереве.
   * @details Возвращает узел с максимальным ключом.
   */
  if (node == nullptr) return nullptr;
  if (node->right_ == nullptr) return node;
  return get_max(node->right_);
}

template <class key_type, class value_type>
size_t tree<key_type, value_type>::recursive_size(tree::Node *node) {
  /**
   * @brief Рекурсивное вычисление размера дерева.
   * @details Размер дерева равен 1 (сам узел) плюс размеры левого и правого
   * поддеревьев.
   */
  if (node == nullptr) return 0;
  size_t left_size = recursive_size(node->left_);
  size_t right_size = recursive_size(node->right_);
  return 1 + left_size + right_size;
}

template <class key_type, class value_type>
bool tree<key_type, value_type>::recursive_insert(tree::Node *node,
                                                  const key_type &key,
                                                  value_type value) {
  /**
   * @brief Рекурсивная вставка нового узла в дерево.
   * @details Узел вставляется в левое или правое поддерево в зависимости от
   * ключа. После вставки высота и баланс узла обновляются.
   */
  bool check_insert = false;
  if (key < node->key_) {
    if (node->left_ == nullptr) {
      node->left_ = new Node(key, value, node);
      check_insert = true;
    } else {
      check_insert = recursive_insert(node->left_, key, value);
    }
  } else if (key > node->key_) {
    if (node->right_ == nullptr) {
      node->right_ = new Node(key, value, node);
      check_insert = true;
    } else {
      check_insert = recursive_insert(node->right_, key, value);
    }
  } else if (key == node->key_) {
    return check_insert;
  }
  set_height(node);
  balance(node);
  return check_insert;
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::iterator
tree<key_type, value_type>::recursive_insert_multiset(tree::Node *node,
                                                      key_type &key,
                                                      value_type value) {
  /**
   * @brief Рекурсивная вставка для мультимножества.
   * @details Если ключ уже существует, вставляется дополнительный узел справа.
   */
  if (key < node->key_) {
    if (node->left_ == nullptr) {
      node->left_ = new Node(key, value, node);
    } else {
      recursive_insert_multiset(node->left_, key, value);
    }
  } else if (key > node->key_) {
    if (node->right_ == nullptr) {
      node->right_ = new Node(key, value, node);
    } else {
      recursive_insert_multiset(node->right_, key, value);
    }
  } else if (key == node->key_) {
    if (node->right_ == nullptr) {
      node->right_ = new Node(key, value, node);
    } else {
      recursive_insert_multiset(node->right_, key, value);
    }
  }
  set_height(node);
  balance(node);
  return find(key);
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *
tree<key_type, value_type>::recursive_delete(tree::Node *node, key_type key) {
  /**
   * @brief Рекурсивное удаление узла из дерева.
   * @details Обрабатываются три случая: 1. Узел не имеет детей. 2. Узел имеет
   * одного потомка. 3. Узел имеет двух потомков.
   */
  if (node == nullptr) return nullptr;
  if (key < node->key_) {
    node->left_ = recursive_delete(node->left_, key);
  } else if (key > node->key_) {
    node->right_ = recursive_delete(node->right_, key);
  } else {
    if (node->left_ == nullptr || node->right_ == nullptr) {
      Node *node_right = node->right_;
      Node *node_left = node->left_;
      Node *node_parent = node->parent_;
      delete node;
      if (node_left == nullptr) {
        node = node_right;
      } else {
        node = node_left;
      }
      if (node != nullptr) node->parent_ = node_parent;
    } else {
      Node *min_in_right = get_min(node->right_);
      node->key_ = min_in_right->key_;
      node->value_ = min_in_right->value_;
      node->right_ = recursive_delete(node->right_, min_in_right->key_);
    }
  }
  if (node != nullptr) {
    set_height(node);
    balance(node);
  }
  return node;
}

template <class key_type, class value_type>
typename tree<key_type, value_type>::Node *
tree<key_type, value_type>::recursive_find(tree::Node *node,
                                           const key_type &key) {
  /**
   * @brief Рекурсивный поиск узла по ключу.
   * @details Возвращает узел с найденным ключом или nullptr.
   */
  if (node == nullptr || node->key_ == key) return node;
  if (key > node->key_) {
    return recursive_find(node->right_, key);
  } else {
    return recursive_find(node->left_, key);
  }
}
}  // namespace s21