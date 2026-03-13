namespace s21 {

/**
 * @brief Конструктор контейнера map с инициализацией из списка инициализации.
 *
 * Данный конструктор инициализирует контейнер `map`, используя список
 * инициализации. Для каждого элемента в списке инициализации вызывается метод
 * `insert` для вставки элемента в контейнер.
 *
 * @param items Список инициализации, содержащий элементы, которые будут
 * вставлены в контейнер map.
 */
template <class key_type, class mapped_type>
map<key_type, mapped_type>::map(std::initializer_list<value_type> const &items)
    : tree<key_type, mapped_type>() {
  for (const auto &item : items) {
    this->insert(item);
  }
}

/**
 * @brief Оператор перемещающего присваивания для контейнера map.
 *
 * Этот оператор перемещает данные из другого контейнера map в текущий.
 * Если текущий и переданный контейнеры разные, данные из `other` перемещаются
 * в текущий контейнер, при этом текущий контейнер очищается и получает новые
 * элементы. Оператор использует перемещение данных с помощью `std::move`.
 *
 * @param other Контейнер, из которого будут перемещены данные.
 * @return Возвращает ссылку на текущий контейнер после перемещения.
 */
template <class key_type, class mapped_type>
map<key_type, mapped_type> &map<key_type, mapped_type>::operator=(
    map &&other) noexcept {
  if (this != &other) {
    tree<key_type, mapped_type>::operator=(std::move(other));
  }
  return *this;
}

/**
 * @brief Оператор копирующего присваивания для контейнера map.
 *
 * Этот оператор копирует данные из другого контейнера map в текущий.
 * Если текущий и переданный контейнеры разные, данные из `other` копируются
 * в текущий контейнер, при этом текущий контейнер заменяет свои элементы
 * новыми, полученными от `other`. Оператор использует стандартный оператор
 * копирования для дерева.
 *
 * @param other Контейнер, из которого будут скопированы данные.
 * @return Возвращает ссылку на текущий контейнер после копирования.
 */
template <class key_type, class mapped_type>
map<key_type, mapped_type> &map<key_type, mapped_type>::operator=(
    const map &other) {
  if (this != &other) {
    tree<key_type, mapped_type>::operator=(other);
  }
  return *this;
}

/**
 * @brief Вставка элемента пары "ключ-значение" в контейнер map.
 *
 * Этот метод вставляет новый элемент в контейнер map. Он вызывает другую версию
 * метода insert, передавая ключ и значение пары, которая является элементом
 * контейнера. Возвращается пара, содержащая итератор на вставленный элемент
 * и флаг, показывающий, было ли добавление успешным.
 *
 * @param value Пара "ключ-значение", которая будет вставлена в контейнер.
 * @return Пара, содержащая итератор на вставленный элемент и флаг успешности
 * вставки.
 */
template <class key_type, class mapped_type>
std::pair<typename map<key_type, mapped_type>::iterator, bool>
map<key_type, mapped_type>::insert(const value_type &value) {
  return insert(value.first, value.second);
}

/**
 * @brief Вставка элемента с указанным ключом и значением в контейнер map.
 *
 * Этот метод пытается вставить элемент с переданным ключом и значением в
 * контейнер map. Если дерево пустое, создается новый узел, в противном случае
 * элемент пытается быть вставленным с помощью рекурсивной вставки. Возвращается
 * пара, содержащая итератор на вставленный элемент и флаг, который указывает,
 * была ли вставка успешной.
 *
 * @param key_type Ключ элемента, который будет вставлен в контейнер.
 * @param obj Значение, ассоциированное с ключом, которое будет вставлено.
 * @return Пара, содержащая итератор на вставленный элемент и флаг успешности
 * вставки.
 */
template <class key_type, class mapped_type>
std::pair<typename map<key_type, mapped_type>::iterator, bool>
map<key_type, mapped_type>::insert(const key_type &key,
                                   const mapped_type &obj) {
  std::pair<iterator, bool> return_value;
  if (tree<key_type, mapped_type>::root_ == nullptr) {
    tree<key_type, mapped_type>::root_ =
        new typename tree<key_type, mapped_type>::Node(key, obj);
    return_value.first = iterator(tree<key_type, mapped_type>::root_);
    return_value.second = true;
  } else {
    bool check_insert = tree<key_type, mapped_type>::recursive_insert(
        tree<key_type, mapped_type>::root_, key, obj);
    return_value.first = find(key);
    return_value.second = check_insert;
  }
  return return_value;
}

/**
 * @brief Оператор разыменования итератора, возвращающий ссылку на элемент.
 *
 * Этот метод разыменовывает итератор, возвращая ссылку на пару "ключ-значение".
 * Если текущий узел итератора пуст (равен nullptr), возвращается фиктивное
 * значение. В противном случае создается пара из ключа и значения узла, и
 * возвращается ссылка на эту пару.
 *
 * @return Ссылка на пару "ключ-значение", ассоциированную с текущим узлом.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::value_type &
map<key_type, mapped_type>::MapIterator::operator*() {
  if (tree<key_type, mapped_type>::Iterator::iter_node_ == nullptr) {
    static value_type fake_value{};
    return fake_value;
  }
  std::pair<const key_type, mapped_type> pr =
      std::make_pair(tree<key_type, mapped_type>::Iterator::iter_node_->key_,
                     tree<key_type, mapped_type>::Iterator::iter_node_->value_);
  std::pair<const key_type, mapped_type> &ref = pr;
  return ref;
}

/**
 * @brief Возвращает значение текущего элемента.
 *
 * Этот метод возвращает значение элемента, на который указывает итератор.
 * Если текущий узел итератора пуст (равен nullptr), возвращается фиктивное
 * значение. В противном случае возвращается значение, ассоциированное с текущим
 * узлом.
 *
 * @return Ссылка на значение текущего элемента контейнера.
 */
template <class key_type, class mapped_type>
mapped_type &map<key_type, mapped_type>::MapIterator::return_value() {
  if (tree<key_type, mapped_type>::Iterator::iter_node_ == nullptr) {
    static mapped_type fake_value{};
    return fake_value;
  }
  return tree<key_type, mapped_type>::Iterator::iter_node_->value_;
}

/**
 * @brief Поиск элемента по ключу.
 *
 * Этот метод ищет элемент в контейнере по указанному ключу. Если элемент
 * найден, возвращается итератор, указывающий на соответствующий узел дерева.
 * Если элемент не найден, возвращается итератор, указывающий на конец
 * контейнера.
 *
 * @param key_type Ключ, по которому выполняется поиск.
 * @return Итератор на найденный элемент или на конец контейнера, если элемент
 * не найден.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::iterator map<key_type, mapped_type>::find(
    const key_type &key) {
  typename tree<key_type, mapped_type>::Node *node =
      tree<key_type, mapped_type>::recursive_find(
          tree<key_type, mapped_type>::root_, key);
  return iterator(node);
}

/**
 * @brief Вставка нового элемента или обновление существующего.
 *
 * Этот метод пытается вставить новый элемент в контейнер. Если элемент с таким
 * ключом уже существует, то его значение обновляется. В случае вставки нового
 * элемента возвращается итератор на него, а также флаг, указывающий на
 * успешность вставки. Если элемент уже был в контейнере, то происходит его
 * удаление и вставка с новым значением.
 *
 * @param key_type Ключ элемента.
 * @param obj Новое значение элемента.
 * @return Пара: итератор на элемент и флаг, указывающий на успешность вставки.
 */
template <class key_type, class mapped_type>
std::pair<typename map<key_type, mapped_type>::iterator, bool>
map<key_type, mapped_type>::insert_or_assign(const key_type &key,
                                             const mapped_type &obj) {
  auto it = find(key);
  if (it != this->end()) {
    erase(it);
    auto pr = insert(key, obj);
    pr.second = false;
    return pr;
  }
  return insert(key, obj);
}

/**
 * @brief Доступ к элементу по ключу с проверкой на существование.
 *
 * Этот метод позволяет получить доступ к значению элемента по указанному ключу.
 * Если элемент с таким ключом отсутствует в контейнере, выбрасывается
 * исключение `std::out_of_range`. Если элемент найден, возвращается ссылка на
 * его значение.
 *
 * @param key_type Ключ элемента.
 * @return Ссылка на значение элемента, соответствующего ключу.
 * @throw std::out_of_range Если элемент с указанным ключом не найден.
 */
template <class key_type, class mapped_type>
mapped_type &map<key_type, mapped_type>::at(const key_type &key) {
  // Доступ к элементу по ключу с проверкой на существование.
  auto it = find(key);  // Находим элемент по ключу.
  if (it == nullptr)
    throw std::out_of_range(
        "Container does not have an element with the specified key_type");
  return it.return_value();
}

/**
 * @brief Оператор доступа к элементу по ключу.
 *
 * Этот оператор позволяет получить доступ к значению элемента по указанному
 * ключу. Если элемент с таким ключом не существует, он будет добавлен в
 * контейнер с значением по умолчанию для типа `T`. После этого возвращается
 * ссылка на значение элемента, соответствующего ключу.
 *
 * @param key_type Ключ элемента.
 * @return Ссылка на значение элемента, соответствующего ключу.
 */
template <class key_type, class mapped_type>
mapped_type &map<key_type, mapped_type>::operator[](const key_type &key) {
  auto it = find(key);
  if (it == nullptr) {
    auto pr = insert(std::make_pair(key, mapped_type()));
    it = pr.first;
  }
  return it.return_value();
}

/**
 * @brief Возвращает итератор на первый элемент (минимальный) в контейнере.
 *
 * Этот метод возвращает итератор, указывающий на минимальный элемент в
 * контейнере. В случае, если дерево не пусто, возвращается итератор на узел с
 * минимальным ключом.
 *
 * @return Итератор на первый элемент в контейнере.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::iterator
map<key_type, mapped_type>::begin() {
  return map<key_type, mapped_type>::MapIterator(
      tree<key_type, mapped_type>::get_min(tree<key_type, mapped_type>::root_));
}

/**
 * @brief Возвращает итератор на конец контейнера (паст-зе-енд).
 *
 * Этот метод возвращает итератор, который указывает за последний элемент
 * контейнера. В случае, если дерево пустое, возвращается итератор на первый
 * элемент (begin). Если дерево не пусто, возвращается итератор на следующий
 * элемент после последнего.
 *
 * @return Итератор на конец контейнера.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::iterator
map<key_type, mapped_type>::end() {
  if (tree<key_type, mapped_type>::root_ == nullptr) return begin();

  typename tree<key_type, mapped_type>::Node *last_node =
      tree<key_type, mapped_type>::get_max(tree<key_type, mapped_type>::root_);
  MapIterator test(nullptr, last_node);
  return test;
}

/**
 * @brief Возвращает константный итератор на первый элемент контейнера.
 *
 * Этот метод возвращает константный итератор, указывающий на минимальный
 * элемент в контейнере. Константный итератор гарантирует, что элементы
 * контейнера не могут быть изменены через этот итератор.
 *
 * @return Константный итератор на первый элемент контейнера.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::const_iterator
map<key_type, mapped_type>::cbegin() const {
  return map<key_type, mapped_type>::ConstMapIterator(
      tree<key_type, mapped_type>::get_min(tree<key_type, mapped_type>::root_));
}

/**
 * @brief Возвращает константный итератор past-the-end контейнера.
 *
 * Этот метод возвращает константный итератор, который указывает на позицию
 * после последнего элемента контейнера. Такой итератор используется для
 * обозначения конца контейнера при итерации, и элементы не могут быть изменены
 * через этот итератор.
 *
 * @return Константный итератор past-the-end контейнера.
 */
template <class key_type, class mapped_type>
typename map<key_type, mapped_type>::const_iterator
map<key_type, mapped_type>::cend() const {
  if (tree<key_type, mapped_type>::root_ == nullptr) return cbegin();

  typename tree<key_type, mapped_type>::Node *last_node =
      tree<key_type, mapped_type>::get_max(tree<key_type, mapped_type>::root_);
  ConstMapIterator test(nullptr, last_node);
  return test;
}

/**
 * @brief Объединяет текущий контейнер с другим контейнером.
 *
 * Этот метод копирует все элементы из другого контейнера в текущий. При этом,
 * если элемент с таким же ключом уже существует в текущем контейнере, он
 * не добавляется. Элементы из другого контейнера, которые были успешно
 * вставлены в текущий, удаляются из другого контейнера.
 *
 * @param other Контейнер, элементы которого будут объединены с текущим.
 */
template <class key_type, class mapped_type>
void map<key_type, mapped_type>::merge(map &other) {
  map const_tree(other);
  iterator const_it = const_tree.begin();
  for (; const_it != const_tree.end(); ++const_it) {
    auto key = (*const_it).first;
    auto obj = (*const_it).second;

    std::pair<iterator, bool> pr = insert(key, obj);
    if (pr.second) other.erase(pr.first);
  }
}

/**
 * @brief Удаляет элемент по итератору.
 *
 * Этот метод удаляет элемент из контейнера, на который указывает итератор.
 * Если дерево пустое или итератор указывает на некорректный узел, операция не
 * выполняется. Если элемент существует, он удаляется из дерева с использованием
 * рекурсивного удаления.
 *
 * @param pos Итератор, указывающий на элемент, который необходимо удалить.
 */
template <class key_type, class mapped_type>
void s21::map<key_type, mapped_type>::erase(
    s21::map<key_type, mapped_type>::iterator pos) {
  if (tree<key_type, mapped_type>::root_ == nullptr ||
      pos.iter_node_ == nullptr)
    return;

  typename tree<key_type, mapped_type>::Node *node_to_delete = pos.iter_node_;

  tree<key_type, mapped_type>::root_ =
      tree<key_type, mapped_type>::recursive_delete(
          tree<key_type, mapped_type>::root_, node_to_delete->key_);
}

/**
 * @brief Вставка нескольких элементов в контейнер.
 *
 * Этот метод принимает несколько элементов в качестве аргументов и вставляет
 * каждый из них в контейнер. Для каждого элемента возвращается пара, содержащая
 * итератор на вставленный элемент и булево значение, которое указывает, была ли
 * вставка успешной (true) или элемент уже существовал (false). Все пары
 * сохраняются в векторе, который затем возвращается.
 *
 * @param args Элементы для вставки.
 * @return Вектор пар (итератор, успех вставки) для каждого элемента.
 */
template <class key_type, class mapped_type>
template <class... Args>
vector<std::pair<typename map<key_type, mapped_type>::iterator, bool>>
map<key_type, mapped_type>::insert_many(Args &&...args) {
  vector<std::pair<typename map<key_type, mapped_type>::iterator, bool>> vec;
  for (const auto &arg : {args...}) {
    vec.push_back(insert(arg));
  }
  return vec;
}

}  // namespace s21
