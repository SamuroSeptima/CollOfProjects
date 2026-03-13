namespace s21 {

/**
 * @brief Конструктор множества с инициализацией списком.
 * Создает множество и заполняет его элементами из переданного
 * списка инициализации.
 * @param items Список значений для инициализации множества.
 */
template <class key_type>
set<key_type>::set(const std::initializer_list<value_type> &items) {
  for (const auto &item : items) {
    tree<key_type, key_type>::insert(item);
  }
}

/**
 * @brief Оператор присваивания для множества.
 *
 * Выполняет глубокое копирование содержимого другого множества в текущее.
 *
 * @param other Ссылка на множество, из которого копируются элементы.
 * @return Ссылка на текущее множество после присваивания.
 */
template <class key_type>
set<key_type> &set<key_type>::operator=(const set &other) {
  if (this != &other) {
    tree<key_type, key_type>::operator=(other);
  }
  return *this;
}

/**
 * @brief Оператор перемещения для множества.
 *
 * Перемещает содержимое другого множества в текущее. После перемещения
 * исходное множество становится пустым.
 *
 * @param other Ссылка на множество, из которого перемещаются элементы.
 * @return Ссылка на текущее множество после перемещения.
 */
template <class key_type>
set<key_type> &set<key_type>::operator=(set &&other) noexcept {
  if (this != &other) {
    tree<key_type, key_type>::operator=(std::move(other));
  }
  return *this;
}

/**
 * @brief Вставка множества элементов в контейнер.
 *
 * Позволяет вставлять несколько элементов в множество за один вызов функции.
 * Для каждого вставленного элемента возвращается пара, содержащая итератор
 * на вставленный элемент (или существующий, если элемент уже был в
 * контейнере) и булевое значение, указывающее на успешность вставки.
 *
 * @tparam Args Параметры типов элементов, которые будут вставлены.
 * @param args Набор элементов для вставки в множество.
 * @return Вектор пар, где каждая пара содержит итератор на элемент и
 *         булевое значение успешности вставки.
 */
template <class key_type>
template <class... Args>
vector<std::pair<typename set<key_type>::iterator, bool>>
set<key_type>::insert_many(Args &&...args) {
  vector<std::pair<iterator, bool>> results;
  results.reserve(sizeof...(args));
  (..., results.emplace_back(
            tree<key_type, key_type>::insert(std::forward<Args>(args))));
  return results;
}
}  // namespace s21