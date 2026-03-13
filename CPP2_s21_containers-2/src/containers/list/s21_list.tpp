namespace s21 {

/**
 * @brief Конструктор по умолчанию для узла списка.
 * @param data Инициализируется значением по умолчанию для типа value_type.
 * @param next_node Указатель на следующий узел, инициализируется как
 * nullptr.
 * @param prev_node Указатель на предыдущий узел, инициализируется как
 * nullptr.
 */
template <class value_type>
list<value_type>::Node::Node() noexcept
    : data{}, next_node{nullptr}, prev_node{nullptr} {}

/**
 * @brief Конструктор узла списка с инициализацией данных и указателей на
 * соседние узлы.
 * @param data_ Значение данных для узла.
 * @param next_node_ Указатель на следующий узел, по умолчанию nullptr.
 * @param prev_node_ Указатель на предыдущий узел, по умолчанию nullptr.
 */
template <class value_type>
list<value_type>::Node::Node(const value_type& data_, Node* next_node_,
                             Node* prev_node_) noexcept
    : data{data_}, next_node{next_node_}, prev_node{prev_node_} {}

/**
 * @brief Конструктор узла списка с инициализацией данных rvalue и
 * указателей на соседние узлы.
 * @param data_ Значение данных для узла, передаваемое по rvalue-ссылке.
 * @param next_node_ Указатель на следующий узел, по умолчанию nullptr.
 * @param prev_node_ Указатель на предыдущий узел, по умолчанию nullptr.
 */
template <class value_type>
list<value_type>::Node::Node(value_type&& data_, Node* next_node_,
                             Node* prev_node_) noexcept
    : data{data_}, next_node{next_node_}, prev_node{prev_node_} {}

/**
 * @brief Геттер для получения данных узла.
 * @return Ссылка на данные узла.
 */
template <class value_type>
typename list<value_type>::value_type&
list<value_type>::Node::get_data() noexcept {
  return data;
}

/**
 * @brief Геттер для получения указателя на следующий узел.
 * @return Указатель на следующий узел в списке.
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::Node::get_next_node()
    const noexcept {
  return next_node;
}

/**
 * @brief Геттер для получения указателя на предыдущий узел.
 * @return Указатель на предыдущий узел в списке.
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::Node::get_prev_node()
    const noexcept {
  return prev_node;
}

/**
 * @brief Сеттер для установки данных узла.
 * @param data_ Новое значение данных для узла.
 */
template <class value_type>
void list<value_type>::Node::set_data(const value_type& data_) noexcept {
  data = data_;
}

/**
 * @brief Сеттер для установки данных узла, принимая rvalue-ссылку.
 * @param data_ Новое значение данных для узла, передаваемое по
 * rvalue-ссылке.
 */
template <class value_type>
void list<value_type>::Node::set_data(value_type&& data_) noexcept {
  data = std::move(data_);
}

/**
 * @brief Сеттер для установки указателя на следующий узел.
 * @param next_node_ Указатель на следующий узел в списке.
 */
template <class value_type>
void list<value_type>::Node::set_next_node(Node* next_node_) noexcept {
  next_node = next_node_;
}

/**
 * @brief Сеттер для установки указателя на предыдущий узел.
 * @param prev_node_ Указатель на предыдущий узел в списке.
 */
template <class value_type>
void list<value_type>::Node::set_prev_node(Node* prev_node_) noexcept {
  prev_node = prev_node_;
}

/**
 * @brief Конструктор по умолчанию для итератора списка.
 * Инициализирует указатель на узел и указатель на список как nullptr.
 */
template <class value_type>
list<value_type>::ListIterator::ListIterator() noexcept
    : iterator_node(nullptr), iterator_list(nullptr) {}

/**
 * @brief Конструктор итератора, инициализирующий его указателем на список.
 * @param iterator_list_ Указатель на список, для которого создается
 * итератор. Если указатель на список не равен nullptr, итератор
 * инициализируется на его первый узел. Если указатель на список равен
 * nullptr, итерируемый узел будет равен nullptr.
 */
template <class value_type>
list<value_type>::ListIterator::ListIterator(
    const list<value_type>* iterator_list_) noexcept
    : iterator_node(iterator_list_ ? iterator_list_->head : nullptr),
      iterator_list(iterator_list_) {}

/**
 * @brief Конструктор итератора, инициализирующий его указателем на узел и
 * список.
 * @param iterator_node_ Указатель на узел, с которого начинает работать
 * итератор.
 * @param iterator_list_ Указатель на список, к которому принадлежит
 * итератор.
 */
template <class value_type>
list<value_type>::ListIterator::ListIterator(
    Node* iterator_node_, const list<value_type>* iterator_list_) noexcept
    : iterator_node(iterator_node_), iterator_list(iterator_list_) {}

/**
 * @brief Конструктор копирования для итератора списка.
 * Инициализирует новый итератор данными другого итератора.
 * @param other Другой итератор, из которого копируются значения.
 */
template <class value_type>
list<value_type>::ListIterator::ListIterator(const ListIterator& other) noexcept
    : iterator_node(other.get_node()), iterator_list(other.get_list()) {}

/**
 * @brief Конструктор перемещения для итератора списка.
 * Перемещает данные из другого итератора и сбрасывает его состояние.
 * @param other Итератор, данные которого перемещаются в новый итератор.
 * После перемещения объект `other` находится в валидном, но
 * неопределенном состоянии.
 */
template <class value_type>
list<value_type>::ListIterator::ListIterator(ListIterator&& other) noexcept
    : iterator_node(other.get_node()), iterator_list(other.get_list()) {
  other.set_node(nullptr);
  other.set_list(nullptr);
}

/**
 * @brief Геттер для получения указателя на узел, на который указывает
 * итератор.
 * @return Указатель на узел, с которым связан итератор.
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::ListIterator::get_node()
    const noexcept {
  return iterator_node;
}

/**
 * @brief Геттер для получения указателя на список, к которому принадлежит
 * итератор.
 * @return Указатель на список, к которому относится итератор.
 */
template <class value_type>
const list<value_type>* list<value_type>::ListIterator::get_list()
    const noexcept {
  return iterator_list;
}

/**
 * @brief Сеттер для установки указателя на узел, на который должен
 * указывать итератор.
 * @param node Новый указатель на узел, который будет связан с итератором.
 */
template <class value_type>
void list<value_type>::ListIterator::set_node(Node* node) noexcept {
  iterator_node = node;
}

/**
 * @brief Сеттер для установки указателя на список, к которому должен
 * относиться итератор.
 * @param list Новый указатель на список, с которым будет связан итератор.
 */
template <class value_type>
void list<value_type>::ListIterator::set_list(
    const list<value_type>* list) noexcept {
  iterator_list = list;
}

/**
 * @brief Оператор разыменования для получения данных узла, на который
 * указывает итератор.
 * @return Ссылка на данные узла, на который указывает итератор.
 * @throws std::runtime_error Если итератор указывает на пустой узел
 * (nullptr).
 */
template <class value_type>
typename list<value_type>::reference list<value_type>::ListIterator::operator*()
    const {
  if (get_node()) {
    return get_node()->get_data();
  } else {
    throw std::runtime_error("Invalid iterator: dereference of a null Node");
  }
}

/**
 * @brief Оператор инкремента для перемещения итератора к следующему узлу.
 * Если итератор указывает на узел, он перемещается к следующему узлу в
 * списке.
 * @return Ссылку на текущий итератор после перемещения.
 */
template <class value_type>
typename list<value_type>::ListIterator&
list<value_type>::ListIterator::operator++() noexcept {
  if (get_node()) {
    set_node(get_node()->get_next_node());
  }
  return *this;
}

/**
 * @brief Оператор декремента для перемещения итератора к предыдущему узлу.
 * Если итератор указывает на узел, он перемещается к предыдущему узлу в
 * списке. Если итератор указывает на начало списка (nullptr), он
 * перемещается к последнему узлу списка.
 * @return Ссылку на текущий итератор после перемещения.
 */
template <class value_type>
typename list<value_type>::ListIterator&
list<value_type>::ListIterator::operator--() noexcept {
  if (get_node()) {
    set_node(get_node()->get_prev_node());
  } else if (get_list()) {
    set_node(get_list()->tail);
  }
  return *this;
}

/**
 * @brief Оператор постфиксного инкремента для перемещения итератора к
 * следующему узлу. Сохраняет текущую позицию итератора, затем перемещает
 * итератор к следующему узлу. Возвращает старую позицию итератора.
 * @param int Неиспользуемый параметр, необходимый для синтаксиса
 * постфиксного инкремента.
 * @return Копию итератора до перемещения.
 */
template <class value_type>
typename list<value_type>::ListIterator
list<value_type>::ListIterator::operator++(int) noexcept {
  ListIterator temp = *this;
  ++(*this);
  return temp;
}

/**
 * @brief Оператор постфиксного декремента для перемещения итератора к
 * предыдущему узлу. Сохраняет текущую позицию итератора, затем перемещает
 * итератор к предыдущему узлу. Возвращает старую позицию итератора.
 * @param int Неиспользуемый параметр, необходимый для синтаксиса
 * постфиксного декремента.
 * @return Копию итератора до перемещения.
 */
template <class value_type>
typename list<value_type>::ListIterator
list<value_type>::ListIterator::operator--(int) noexcept {
  ListIterator temp = *this;
  --(*this);
  return temp;
}

/**
 * @brief Оператор присваивания копированием для итератора.
 * Копирует данные другого итератора, включая указатель на узел и список.
 * @param other Итератор, данные которого копируются.
 * @return Ссылку на текущий итератор после присваивания.
 */
template <class value_type>
typename list<value_type>::ListIterator&
list<value_type>::ListIterator::operator=(const ListIterator& other) noexcept {
  set_node(other.get_node());
  set_list(other.get_list());
  return *this;
}

/**
 * @brief Оператор присваивания перемещением для итератора.
 * Перемещает данные из другого итератора, включая указатель на узел и
 * список. После перемещения устанавливает в исходном итераторе пустые
 * значения.
 * @param other Итератор, данные которого перемещаются.
 * @return Ссылку на текущий итератор после присваивания.
 */
template <class value_type>
typename list<value_type>::ListIterator&
list<value_type>::ListIterator::operator=(ListIterator&& other) noexcept {
  set_node(other.get_node());
  set_list(other.get_list());
  other.set_node(nullptr);
  other.set_list(nullptr);
  return *this;
}

/**
 * @brief Оператор сравнения для проверки равенства двух итераторов.
 * Сравнивает итераторы по их узлам и спискам, на которые они указывают.
 * @param other Итератор, с которым выполняется сравнение.
 * @return true, если итераторы равны (указывает на тот же узел и список);
 * false в противном случае.
 */
template <class value_type>
bool list<value_type>::ListIterator::operator==(
    const ListIterator& other) const noexcept {
  return get_node() == other.get_node() && get_list() == other.get_list();
}

/**
 * @brief Оператор сравнения для проверки неравенства двух итераторов.
 * Использует оператор `operator==` для проверки неравенства итераторов.
 * @param other Итератор, с которым выполняется сравнение.
 * @return true, если итераторы не равны (указывает на разные узлы или
 * списки); false в противном случае.
 */
template <class value_type>
bool list<value_type>::ListIterator::operator!=(
    const ListIterator& other) const noexcept {
  return !(*this == other);
}

template <class value_type>
list<value_type>::ListConstIterator::ListConstIterator() noexcept
    : ListIterator() {}

template <class value_type>
list<value_type>::ListConstIterator::ListConstIterator(
    const list<value_type>* iterator_list_) noexcept
    : ListIterator(iterator_list_) {}

template <class value_type>
list<value_type>::ListConstIterator::ListConstIterator(
    Node* iterator_node_, const list<value_type>* iterator_list_) noexcept
    : ListIterator(iterator_node_, iterator_list_) {}

template <class value_type>
list<value_type>::ListConstIterator::ListConstIterator(
    const ListConstIterator& other) noexcept
    : ListIterator(other) {}

template <class value_type>
list<value_type>::ListConstIterator::ListConstIterator(
    ListConstIterator&& other) noexcept
    : ListIterator(std::move(other)) {}

template <class value_type>
typename list<value_type>::const_reference
list<value_type>::ListConstIterator::operator*() const {
  return ListIterator::operator*();
}

template <class value_type>
typename list<value_type>::ListConstIterator&
list<value_type>::ListConstIterator::operator++() noexcept {
  ListIterator::operator++();
  return *this;
}

template <class value_type>
typename list<value_type>::ListConstIterator&
list<value_type>::ListConstIterator::operator--() noexcept {
  ListIterator::operator--();
  return *this;
}

template <class value_type>
typename list<value_type>::ListConstIterator
list<value_type>::ListConstIterator::operator++(int) noexcept {
  ListConstIterator temp = *this;
  ListIterator::operator++(0);
  return temp;
}

template <class value_type>
typename list<value_type>::ListConstIterator
list<value_type>::ListConstIterator::operator--(int) noexcept {
  ListConstIterator temp = *this;
  ListIterator::operator--(0);
  return temp;
}

template <class value_type>
bool list<value_type>::ListConstIterator::operator==(
    const ListConstIterator& other) const noexcept {
  return ListIterator::operator==(other);
}

template <class value_type>
bool list<value_type>::ListConstIterator::operator!=(
    const ListConstIterator& other) const noexcept {
  return ListIterator::operator!=(other);
}

/**
 * @brief Конструктор по умолчанию для списка.
 * Инициализирует пустой список, устанавливая указатели на первый и последний
 * узел в nullptr.
 */
template <class value_type>
list<value_type>::list() noexcept : head{nullptr}, tail{nullptr} {}

/**
 * @brief Конструктор для создания списка с заданным количеством элементов.
 * @param n Количество элементов в списке. Если n == 0, список остается
 * пустым.
 *
 * Для каждого элемента в списке создается новый узел. Узлы связаны между
 * собой указателями на следующий и предыдущий элементы. Указатели на первый и
 * последний узлы (head и tail) инициализируются соответствующим образом.
 */
template <class value_type>
list<value_type>::list(size_type n) {
  if (n == 0) {
    head = tail = nullptr;
    return;
  }

  Node* prev = nullptr;
  for (size_type i = 0; i < n; ++i) {
    Node* new_node = new Node();
    if (prev) {
      prev->set_next_node(new_node);
      new_node->set_prev_node(prev);
    }
    prev = new_node;
    if (i == 0) {
      head = new_node;
    }
  }
  tail = prev;
}

/**
 * @brief Конструктор для создания списка из инициализирующего списка.
 * @param items Инициализирующий список, содержащий элементы для добавления в
 * новый список.
 *
 * Каждый элемент инициализирующего списка добавляется как новый узел в
 * двусвязный список. Узлы связываются между собой через указатели на
 * следующий и предыдущий узлы. Указатели на первый (head) и последний (tail)
 * узлы инициализируются соответствующим образом.
 */
template <class value_type>
list<value_type>::list(const std::initializer_list<value_type>& items) {
  if (items.size() == 0) {
    head = tail = nullptr;
    return;
  }

  head = new Node;
  head->set_prev_node(nullptr);
  Node* temp = head;
  Node* prev = head;

  auto iterator_st = items.begin();
  head->set_data(*iterator_st);
  ++iterator_st;

  for (; iterator_st != items.end(); ++iterator_st) {
    prev = head;
    head->set_next_node(new Node);
    head = head->get_next_node();
    head->set_prev_node(prev);
    head->set_data(*iterator_st);
  }

  head->set_next_node(nullptr);
  tail = head;
  head = temp;
}

/**
 * @brief Конструктор копирования для создания нового списка на основе другого
 * списка.
 * @param l Ссылка на список, из которого копируются элементы.
 *
 * Если исходный список не пуст, создаются новые узлы, и данные из исходного
 * списка копируются в новый список. Связи между узлами сохраняются с помощью
 * указателей на следующий и предыдущий узел. В случае, если исходный список
 * пуст, новый список также инициализируется как пустой.
 */
template <class value_type>
list<value_type>::list(const list<value_type>& l) noexcept {
  if (l.head != nullptr) {
    head = new Node;
    head->set_prev_node(nullptr);
    Node* temp = head;
    Node* current = head;

    auto const_iterator = l.cbegin();
    current->set_data(*const_iterator);
    ++const_iterator;

    for (; const_iterator != l.cend(); ++const_iterator) {
      current->set_next_node(new Node);
      temp = current;
      current = current->get_next_node();
      current->set_prev_node(temp);
      current->set_data(*const_iterator);
    }

    current->set_next_node(nullptr);
    tail = current;
  } else {
    head = tail = nullptr;
  }
}

/**
 * @brief Конструктор перемещения для инициализации нового списка из
 * временного списка.
 * @param l Временный список, чьи данные будут перенесены в новый список.
 *
 * Этот конструктор перенаправляет указатели на голову и хвост исходного
 * списка в новый список, а затем обнуляет указатели в исходном списке,
 * оставляя его в пустым. Это позволяет эффективно перенести данные без
 * необходимости их копирования.
 */
template <class value_type>
list<value_type>::list(list<value_type>&& l) noexcept {
  head = l.head;
  tail = l.tail;
  l.head = nullptr;
  l.tail = nullptr;
}

/**
 * @brief Деструктор для освобождения памяти, занятой списком.
 *
 * Этот деструктор проходит по всем элементам списка, начиная с головы, и
 * удаляет каждый узел, освобождая выделенную память. В конце обнуляются
 * указатели на голову и хвост списка, чтобы предотвратить использование
 * несуществующих указателей после удаления.
 */
template <class value_type>
list<value_type>::~list() noexcept {
  if (head != nullptr) {
    Node* current = head;
    while (current != nullptr) {
      Node* next_node = current->get_next_node();
      delete current;
      current = next_node;
    }
  }
  head = tail = nullptr;
}

/**
 * @brief Оператор присваивания для списка.
 *
 * Этот оператор присваивает содержимое другого списка текущему объекту.
 * Вначале освобождается память, занятная элементами текущего списка. Затем
 * происходит копирование данных из другого списка. В случае, если оба списка
 * одинаковы, присваивание не выполняется.
 *
 * @param l Список, содержимое которого копируется в текущий объект.
 * @return Ссылку на текущий объект списка после присваивания.
 *
 * @note Если текущий объект и переданный список одинаковы (например, они
 * указывают на один и тот же список), то операция присваивания не
 * выполняется.
 */
template <class value_type>
list<value_type>& list<value_type>::operator=(list<value_type>& l) noexcept {
  if (this->head == l.head) return *this;

  while (this->head != nullptr) {
    Node* next_node = this->head->get_next_node();
    delete this->head;
    this->head = next_node;
  }
  this->head = nullptr;
  this->tail = nullptr;

  if (l.head == nullptr) return *this;

  this->head = new Node();
  this->tail = this->head;
  this->head->set_prev_node(nullptr);

  auto const_iterator = l.cbegin();
  this->head->set_data(*const_iterator);
  ++const_iterator;

  for (; const_iterator != l.cend(); ++const_iterator) {
    this->tail->set_next_node(new Node);
    Node* temp = this->tail;
    this->tail = this->tail->get_next_node();
    this->tail->set_prev_node(temp);
    this->tail->set_data(*const_iterator);
  }

  this->tail->set_next_node(nullptr);

  return *this;
}

/**
 * @brief Оператор присваивания перемещением для списка.
 *
 * Этот оператор присваивает содержимое одного списка другому, выполняя
 * перемещение данных. После перемещения исходный список становится пустым, а
 * все данные и указатели передаются новому списку. Если текущий объект и
 * переданный список одинаковы, присваивание не выполняется.
 *
 * @param l Список, данные из которого перемещаются в текущий объект.
 * @return Ссылку на текущий объект списка после присваивания.
 *
 * @note Важно: после перемещения исходный список становится пустым (его
 * указатели на начало и конец равны nullptr), и он не должен использоваться
 * далее.
 */
template <class value_type>
list<value_type>& list<value_type>::operator=(list<value_type>&& l) noexcept {
  if (this == &l) return *this;

  if (head != nullptr) {
    Node* current = head;
    while (current != nullptr) {
      Node* next_node = current->get_next_node();
      delete current;
      current = next_node;
    }
  }

  head = l.head;
  tail = l.tail;

  l.head = nullptr;
  l.tail = nullptr;

  return *this;
}

/**
 * @brief Возвращает ссылку на первый элемент списка.
 *
 * Этот метод предоставляет доступ к первому элементу списка. Если список
 * пуст, будет выброшено исключение `std::runtime_error`. Используется для
 * чтения данных первого элемента без возможности их изменения.
 *
 * @return Ссылку на данные первого элемента списка.
 * @throws std::runtime_error Если список пуст (head == nullptr).
 */
template <class value_type>
typename list<value_type>::const_reference list<value_type>::front() const {
  if (head == nullptr) {
    throw std::runtime_error("Attempt to access front() of an empty list.");
  }
  return head->get_data();
}

/**
 * @brief Возвращает ссылку на последний элемент списка.
 *
 * Этот метод предоставляет доступ к последнему элементу списка. Если список
 * пуст, будет выброшено исключение `std::runtime_error`. Используется для
 * чтения данных последнего элемента без возможности их изменения.
 *
 * @return Ссылку на данные последнего элемента списка.
 * @throws std::runtime_error Если список пуст (tail == nullptr).
 */
template <class value_type>
typename list<value_type>::const_reference list<value_type>::back() const {
  if (tail == nullptr) {
    throw std::runtime_error("Attempt to access back() of an empty list.");
  }
  return tail->get_data();
}

/**
 * @brief Возвращает итератор на первый элемент списка.
 *
 * Этот метод возвращает итератор, который указывает на первый элемент списка.
 * Если список пуст, итератор будет указывать на конец списка.
 *
 * @return Итератор, указывающий на первый элемент списка, или конец списка,
 * если он пуст.
 */
template <class value_type>
typename list<value_type>::iterator list<value_type>::begin() noexcept {
  s21::list<value_type>::iterator temp(this);
  if (head != nullptr) {
    temp.set_node(head);
  }
  return temp;
}

/**
 * @brief Возвращает итератор на конец списка.
 *
 * Этот метод возвращает итератор, который указывает на "псевдоконечный"
 * элемент списка, который находится после последнего реального элемента.
 * Такой итератор используется для обозначения конца списка.
 *
 * @return Итератор, указывающий на конец списка (следующий за последним
 * элементом).
 */
template <class value_type>
typename list<value_type>::iterator list<value_type>::end() noexcept {
  list<value_type>::iterator temp(this);
  temp.set_node(nullptr);
  return temp;
}

/**
 * @brief Возвращает константный итератор на начало списка.
 *
 * Этот метод возвращает константный итератор, который указывает на первый
 * элемент списка, позволяя только чтение данных без возможности их изменения.
 * Константный итератор полезен для обхода списка в ситуациях, когда
 * необходимо обеспечить неизменность данных.
 *
 * @return Константный итератор, указывающий на начало списка.
 */
template <class value_type>
typename list<value_type>::const_iterator list<value_type>::cbegin()
    const noexcept {
  list<value_type>::const_iterator temp(this);
  return temp;
}

/**
 * @brief Возвращает константный итератор, указывающий на конец списка.
 *
 * Этот метод возвращает константный итератор, который указывает на элемент,
 * следующий после последнего элемента списка. Константный итератор не
 * позволяет изменять данные в контейнере и используется для безопасного
 * обхода списка с гарантией, что данные не будут изменены.
 *
 * @return Константный итератор, указывающий на конец списка.
 */
template <class value_type>
typename list<value_type>::const_iterator list<value_type>::cend()
    const noexcept {
  list<value_type>::const_iterator temp(this);
  if (tail != nullptr) {
    temp.set_node(tail->get_next_node());
  }
  return temp;
}

/**
 * @brief Проверяет, пуст ли список.
 *
 * Этот метод проверяет, содержит ли список элементы. Если в списке нет
 * элементов, то метод возвращает `true`, в противном случае — `false`.
 *
 * @return `true`, если список пуст, и `false`, если список содержит хотя бы
 * один элемент.
 */
template <class value_type>
bool list<value_type>::empty() const noexcept {
  return head == nullptr;
}

/**
 * @brief Возвращает количество элементов в списке.
 *
 * Этот метод перебирает все элементы списка с помощью константного итератора
 * и подсчитывает их количество. Метод возвращает размер списка (количество
 * элементов).
 *
 * @return Количество элементов в списке.
 */
template <class value_type>
typename list<value_type>::size_type list<value_type>::size() const noexcept {
  size_type list_count_nodes = 0;
  for (auto const_iterator = this->cbegin(); const_iterator != this->cend();
       ++const_iterator) {
    list_count_nodes++;
  }
  return list_count_nodes;
}

/**
 * @brief Возвращает максимально возможный размер списка.
 *
 * Этот метод вычисляет максимально возможный размер списка, основываясь на
 * максимальном значении для типа `size_type` и размере одного элемента списка
 * (узла). Результат делится на размер ноды, чтобы учесть ограничения на
 * количество элементов, которое может быть размещено в памяти.
 *
 * @return Максимально возможный размер списка.
 */
template <class value_type>
typename list<value_type>::size_type list<value_type>::max_size()
    const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(Node);
}

/**
 * @brief Очищает список, удаляя все элементы.
 *
 * Этот метод очищает весь список, удаляя все узлы, начиная с головы списка.
 * После удаления всех узлов указатели `head` и `tail` устанавливаются в
 * `nullptr`, что означает, что список пуст.
 */
template <class value_type>
void list<value_type>::clear() noexcept {
  while (head != nullptr) {
    Node* temp = head;
    head = head->get_next_node();
    delete temp;
  }
  tail = nullptr;
}

/**
 * @brief Вставляет новый элемент в список на указанную позицию.
 *
 * Этот метод вставляет новый элемент в список перед элементом, на который
 * указывает итератор `pos`. Если итератор указывает на конец списка (или
 * `nullptr`), то элемент будет добавлен в конец списка. Если итератор
 * указывает на начало списка, новый элемент будет добавлен в начало. Вставка
 * осуществляется путем изменения указателей на соседние узлы (prev и next).
 *
 * @param pos Итератор, указывающий на позицию перед которой будет вставлен
 * новый элемент.
 * @param value Значение, которое будет вставлено в новый элемент.
 * @return Итератор, указывающий на только что вставленный элемент.
 */
template <class value_type>
typename list<value_type>::iterator list<value_type>::insert(
    list<value_type>::iterator pos, const_reference value) {
  if (pos.get_node() == nullptr) {
    push_back(value);
  } else if (pos.get_node()->get_prev_node() == nullptr) {
    push_front(value);
    --pos;
  } else {
    Node* left = pos.get_node()->get_prev_node();
    Node* right = pos.get_node();
    pos.set_node(new Node());
    pos.get_node()->set_data(value);
    pos.get_node()->set_prev_node(left);
    pos.get_node()->set_next_node(right);
    left->set_next_node(pos.get_node());
    right->set_prev_node(pos.get_node());
  }

  return pos;
}

/**
 * @brief Удаляет элемент из списка, на который указывает итератор.
 *
 * Этот метод удаляет элемент, на который указывает итератор `pos`, из списка.
 * В зависимости от того, является ли удаляемый элемент первым или последним в
 * списке, будет вызвана соответствующая операция удаления элемента из начала
 * или конца списка. Если элемент находится в середине, то его соседние
 * элементы будут перенастроены так, чтобы правильно связать оставшиеся
 * элементы, а сам элемент будет удален.
 *
 * @param pos Итератор, указывающий на элемент, который необходимо удалить.
 */
template <class value_type>
void list<value_type>::erase(list<value_type>::iterator pos) noexcept {
  if (pos.get_node() != nullptr) {
    if (pos.get_node()->get_prev_node() == nullptr) {
      pop_front();
    } else if (pos.get_node()->get_next_node() == nullptr) {
      pop_back();
    } else {
      pos.get_node()->get_prev_node()->set_next_node(
          pos.get_node()->get_next_node());
      pos.get_node()->get_next_node()->set_prev_node(
          pos.get_node()->get_prev_node());
      delete pos.get_node();
    }
  }
}

/**
 * @brief Удаляет узел из списка.
 *
 * Этот метод удаляет узел из списка. Если узел является первым (головой),
 * вызывается метод для удаления первого элемента. Если узел является
 * последним (хвостом), вызывается метод для удаления последнего элемента. Для
 * узлов в середине списка удаляются связи с соседними узлами и сам узел.
 *
 * @param node Указатель на узел, который должен быть удален.
 */
template <class value_type>
void list<value_type>::delete_node(list<value_type>::Node* node) noexcept {
  if (node == nullptr) {
    return;
  }

  if (node->get_prev_node() == nullptr) {
    pop_front();
  } else if (node->get_next_node() == nullptr) {
    pop_back();
  } else {
    Node* prev = node->get_prev_node();
    Node* next = node->get_next_node();

    prev->set_next_node(next);
    next->set_prev_node(prev);

    delete node;
  }
}

/**
 * @brief Добавляет новый элемент в конец списка.
 *
 * Этот метод создает новый узел, содержащий переданное значение, и добавляет
 * его в конец списка. Если список пуст, новый элемент становится и головой, и
 * хвостом.
 *
 * @param value Значение, которое будет добавлено в конец списка.
 */
template <class value_type>
void list<value_type>::push_back(const_reference value) {
  Node* new_node = new Node();
  new_node->set_data(value);
  new_node->set_next_node(nullptr);

  if (tail != nullptr) {
    tail->set_next_node(new_node);
    new_node->set_prev_node(tail);
    tail = new_node;
  } else {
    head = tail = new_node;
    new_node->set_prev_node(nullptr);
  }
}

/**
 * @brief Удаляет последний элемент списка.
 *
 * Этот метод удаляет последний элемент из списка. Если список содержит только
 * один элемент, он удаляется, и список становится пустым. Если список
 * содержит несколько элементов, последний элемент удаляется, и хвост
 * сдвигается на предыдущий элемент.
 */
template <class value_type>
void list<value_type>::pop_back() noexcept {
  if (tail == nullptr) return;

  Node* to_delete = tail;

  if (tail->get_prev_node() != nullptr) {
    tail = tail->get_prev_node();
    tail->set_next_node(nullptr);
  } else {
    head = tail = nullptr;
  }

  delete to_delete;
}

/**
 * @brief Добавляет элемент в начало списка.
 *
 * Этот метод добавляет новый элемент в начало списка. Если список не пуст,
 * создается новый узел, который становится головой списка, а предыдущая
 * голова списка сдвигается на одну позицию. Новый элемент устанавливается как
 * первый узел. Если список пуст, новый узел становится и головой, и хвостом
 * списка.
 *
 * @param value Значение, которое будет храниться в новом элементе списка.
 */
template <class value_type>
void list<value_type>::push_front(const_reference value) {
  Node* new_node = new Node();
  new_node->set_data(value);

  if (head != nullptr) {
    new_node->set_next_node(head);
    head->set_prev_node(new_node);
  } else {
    tail = new_node;
  }

  head = new_node;
  head->set_prev_node(nullptr);
}

/**
 * @brief Удаляет первый элемент списка.
 *
 * Этот метод удаляет первый элемент списка. Если список пуст, метод ничего не
 * делает. После удаления первый элемент становится следующим, если он
 * существует. Если список становится пустым, хвост также обновляется на
 * nullptr.
 */
template <class value_type>
void list<value_type>::pop_front() noexcept {
  if (head != nullptr) {
    Node* temp = head;

    if (head->get_next_node() != nullptr) {
      head = head->get_next_node();
      head->set_prev_node(nullptr);
    } else {
      head = tail = nullptr;
    }

    delete temp;
  }
}

/**
 * @brief Обменивает содержимое двух списков.
 *
 * Этот метод меняет местами элементы двух списков. Обмениваются указатели на
 * головы и хвосты, а также их содержимое. После выполнения этого метода
 * первый список станет вторым, и наоборот.
 *
 * @note Если один из списков пуст, то метод просто меняет указатели между
 * ними.
 */
template <class value_type>
void list<value_type>::swap(list<value_type>& other) noexcept {
  if (this == &other) {
    return;
  }

  Node* temp_head = head;
  Node* temp_tail = tail;

  head = other.head;
  tail = other.tail;

  other.head = temp_head;
  other.tail = temp_tail;
}

/**
 * @brief Переворачивает список ин-место.
 *
 * Этот метод инвертирует порядок элементов в текущем списке, изменяя
 * указатели на предыдущий и следующий элементы для каждого узла. После его
 * выполнения первый элемент списка становится последним, второй —
 * предпоследним и так далее.
 *
 * Алгоритм не требует дополнительной памяти для нового списка и работает
 * ин-место.
 *
 * @note Если список пуст или содержит только один элемент, метод ничего не
 * делает.
 */
template <class value_type>
void list<value_type>::reverse() noexcept {
  if (head == nullptr || head == tail) {
    return;
  }

  Node* current = head;
  Node* temp = nullptr;

  while (current != nullptr) {
    temp = current->get_next_node();
    current->set_next_node(current->get_prev_node());
    current->set_prev_node(temp);

    current = current->get_prev_node();
  }

  temp = head;
  head = tail;
  tail = temp;
}

/**
 * @brief Удаляет дубликаты подряд идущих элементов в списке.
 *
 * Метод проходит по списку и удаляет все элементы, которые имеют такое же
 * значение, как и предыдущий элемент. Только подряд идущие одинаковые
 * элементы считаются дубликатами. Если элемент встречается несколько раз
 * подряд, все такие элементы, кроме первого, будут удалены.
 *
 * @note Если список пуст или содержит только один элемент, метод не выполняет
 * никаких действий.
 */
template <class value_type>
void list<value_type>::unique() {
  Node* temp = head;

  while (temp != nullptr && temp->get_next_node() != nullptr) {
    if (temp->get_data() == temp->get_next_node()->get_data()) {
      Node* to_delete = temp->get_next_node();
      temp->set_next_node(to_delete->get_next_node());
      if (to_delete->get_next_node() != nullptr) {
        to_delete->get_next_node()->set_prev_node(temp);
      } else {
        tail = temp;
      }
      delete to_delete;
    } else {
      temp = temp->get_next_node();
    }
  }
}

/**
 * @brief Сортирует список в порядке возрастания с помощью алгоритма
 * сортировки слиянием.
 *
 * Метод выполняет сортировку элементов списка. Если список пуст или содержит
 * только один элемент, сортировка не производится.
 * Для сортировки используется алгоритм слияния, который эффективно делит
 * список на две половины, рекурсивно сортирует их и затем сливает
 * отсортированные половины.
 */
template <class value_type>
void list<value_type>::sort() {
  if (head == nullptr || head == tail) {
    return;
  }

  head = merge_sort(head);
  tail = head;
  while (tail->get_next_node() != nullptr) {
    tail = tail->get_next_node();
  }
}

// Дополнительные методы (использующиеся в sort) для быстрой сортировки

/**
 * @brief Выполняет рекурсивную сортировку списка с помощью алгоритма
 * сортировки слиянием.
 *
 * Метод принимает узел списка и рекурсивно разделяет его на две части, пока
 * не дойдет до базового случая, когда список либо пуст, либо состоит из
 * одного элемента. Затем происходит слияние отсортированных частей с
 * использованием метода merge_left_right.
 *
 * @param node Указатель на узел списка, с которого начинается сортировка.
 *
 * @return Указатель на отсортированный узел.
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::merge_sort(Node* node) {
  if (node == nullptr || node->get_next_node() == nullptr) {
    return node;
  }

  Node* middle = get_middle(node);
  Node* next_of_middle = middle->get_next_node();

  middle->set_next_node(nullptr);

  Node* left = merge_sort(node);
  Node* right = merge_sort(next_of_middle);

  return merge_left_right(left, right);
}

/**
 * @brief Выполняет слияние двух отсортированных подсписков в один
 * отсортированный список.
 *
 * Этот метод сливает два отсортированных списка (слева и справа) в один,
 * выбирая наименьший элемент из каждого списка на каждом шаге. Для этого
 * используется вспомогательный узел. После слияния оставшиеся элементы из
 * одного из списков добавляются в конец итогового списка.
 *
 * @param l Указатель на первый узел левого отсортированного списка.
 * @param r Указатель на первый узел правого отсортированного списка.
 *
 * @return Указатель на отсортированный список, полученный в результате
 * слияния двух подсписков.
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::merge_left_right(Node* l,
                                                                    Node* r) {
  Node dummy;
  Node* tail = &dummy;

  while (l != nullptr && r != nullptr) {
    if (l->get_data() <= r->get_data()) {
      tail->set_next_node(l);
      l->set_prev_node(tail);
      l = l->get_next_node();
    } else {
      tail->set_next_node(r);
      r->set_prev_node(tail);
      r = r->get_next_node();
    }
    tail = tail->get_next_node();
  }

  if (l != nullptr) {
    tail->set_next_node(l);
    l->set_prev_node(tail);
  } else {
    tail->set_next_node(r);
    r->set_prev_node(tail);
  }

  return dummy.get_next_node();
}

/**
 * @brief Находит и возвращает средний элемент списка.
 *
 * Этот метод использует два указателя (медленный и быстрый). Медленный
 * указатель перемещается по списку на один элемент за раз, а быстрый — на
 * два. Когда быстрый указатель достигнет конца списка, медленный указатель
 * будет указывать на его середину. Метод полезен для разделения списка
 * пополам в алгоритмах сортировки.
 *
 * @param node Указатель на первый элемент списка.
 *
 * @return Указатель на средний узел списка. Если список пуст или содержит
 * один элемент, возвращается указатель на этот элемент (или nullptr, если
 * список пуст).
 */
template <class value_type>
typename list<value_type>::Node* list<value_type>::get_middle(Node* node) {
  if (node == nullptr) {
    return nullptr;
  }

  Node* slow = node;
  Node* fast = node->get_next_node();

  while (fast != nullptr) {
    fast = fast->get_next_node();
    if (fast != nullptr) {
      slow = slow->get_next_node();
      fast = fast->get_next_node();
    }
  }

  return slow;
}

/**
 * @brief Объединяет два отсортированных списка в один, добавляя элементы из
 * второго списка в конец первого.
 *
 * Этот метод сливает два отсортированных списка в один. Элементы из второго
 * списка вставляются в первый в порядке их значений, таким образом
 * сохраняется отсортированность списка. Если один из списков пуст, второй
 * список просто перенаправляется в первый. После слияния список будет
 * отсортирован заново.
 *
 * @param other Список, элементы которого будут добавлены в текущий список.
 * Содержимое списка `other` будет интегрировано в текущий список, после чего
 * `other` будет очищен.
 */
template <class value_type>
void list<value_type>::merge(list<value_type>& other) {
  if (other.head == nullptr) return;

  if (head == nullptr) {
    head = other.head;
    tail = other.tail;
    other.head = other.tail = nullptr;
    return;
  }

  Node* left = head;
  Node* right = other.head;

  while (left != nullptr && right != nullptr) {
    if (left->get_data() <= right->get_data()) {
      left = left->get_next_node();
    } else {
      Node* temp = right;
      right = right->get_next_node();

      temp->set_next_node(left);
      if (left != nullptr) {
        left->set_prev_node(temp);
      }
      left = temp;
    }
  }

  if (right != nullptr) {
    tail->set_next_node(right);
    right->set_prev_node(tail);
    tail = other.tail;
  }

  other.head = other.tail = nullptr;

  sort();
}

/**
 * @brief Сливает два списка, вставляя один в другой.
 *
 * Этот метод вставляет все элементы из списка `other` в текущий список на
 * позицию, определяемую итератором `pos`. Если список `other` пуст, метод
 * ничего не делает. Элементы из списка `other` будут вставлены в текущий
 * список, изменяя его структуру.
 *
 * @param pos Итератор, указывающий на позицию в текущем списке, куда будут
 * вставлены элементы.
 * @param other Список, элементы которого будут вставлены в текущий список.
 *
 * @note После выполнения метода список `other` становится пустым. Метод
 * изменяет связи между узлами в текущем списке и списке `other`.
 */
template <class value_type>
void list<value_type>::splice(list<value_type>::const_iterator pos,
                              list<value_type>& other) noexcept {
  if (other.head == nullptr) return;

  Node* other_head = other.head;
  Node* other_tail = other.tail;
  Node* pos_node = pos.get_node();

  if (pos_node == nullptr) {
    if (tail) {
      tail->set_next_node(other_head);
      other_head->set_prev_node(tail);
    } else {
      head = other_head;
    }
    tail = other_tail;
  } else if (pos_node == head) {
    other_tail->set_next_node(head);
    head->set_prev_node(other_tail);
    head = other_head;
  } else {
    Node* prevNode = pos_node->get_prev_node();
    other_tail->set_next_node(pos_node);
    pos_node->set_prev_node(other_tail);

    prevNode->set_next_node(other_head);
    other_head->set_prev_node(prevNode);
  }

  other.head = nullptr;
  other.tail = nullptr;
}

/**
 * @brief Вставляет несколько элементов в список на заданную позицию.
 *
 * Этот метод позволяет вставить несколько элементов в список начиная с
 * позиции, определяемой итератором `pos`. Элементы передаются через параметры
 * шаблона `Args...`, и каждый из них вставляется по очереди. Вставка
 * выполняется с использованием метода `insert` для каждого элемента, после
 * чего итератор сдвигается к следующей позиции.
 *
 * @tparam Args Типы элементов, которые будут вставлены в список.
 *
 * @param pos Итератор, указывающий на позицию, на которую будут вставлены
 * элементы.
 * @param args Элементы, которые будут вставлены в список.
 *
 * @return Итератор, указывающий на позицию, следующую после последнего
 * вставленного элемента.
 *
 * @note Позиция после последнего вставленного элемента возвращается как
 * результат. Каждый элемент вставляется поочередно с увеличением позиции.
 */
template <class value_type>
template <class... Args>
typename list<value_type>::iterator list<value_type>::insert_many(
    const_iterator pos, Args&&... args) {
  // Инициализация итератора pos_ через конструктор ListIterator.
  iterator pos_ =
      iterator(pos.get_node(),
               pos.get_list());  // Конструктор с использованием списка и узла.

  for (const auto& arg : {std::forward<Args>(args)...}) {
    pos_ = insert(pos_, arg);
    ++pos_;  // Используем префиксный инкремент
  }

  return pos_;
}

/**
 * @brief Вставляет несколько элементов в конец списка.
 *
 * Этот метод позволяет вставить несколько элементов в конец списка.
 * Элементы передаются через параметры шаблона `Args...` и вставляются в
 * список один за другим, используя метод `push_back` для каждого
 * элемента.
 *
 * @tparam Args Типы элементов, которые будут вставлены в список.
 *
 * @param args Элементы, которые будут вставлены в конец списка.
 *
 * @note Элементы вставляются в том порядке, в котором они передаются в
 * качестве аргументов.
 */
template <class value_type>
template <class... Args>
void list<value_type>::insert_many_back(Args&&... args) {
  for (const auto& arg : {std::forward<Args>(args)...}) {
    push_back(arg);
  }
}

/**
 * @brief Вставляет несколько элементов в начало списка.
 *
 * Этот метод позволяет вставить несколько элементов в начало списка. Элементы
 * передаются через параметры шаблона `Args...` и вставляются в список один за
 * другим, используя метод `push_front` для каждого элемента.
 *
 * @tparam Args Типы элементов, которые будут вставлены в список.
 *
 * @param args Элементы, которые будут вставлены в начало списка.
 *
 * @note Элементы вставляются в том порядке, в котором они передаются в
 * качестве аргументов.
 */
template <class value_type>
template <class... Args>
void list<value_type>::insert_many_front(Args&&... args) {
  for (const auto& arg : {std::forward<Args>(args)...}) {
    push_front(arg);
  }
}

}  // namespace s21
