#ifndef VECTOR_ITERATOR
#define VECTOR_ITERATOR

namespace s21 {

/**
 * @brief Конструктор по умолчанию инициализирует итератор нулевым указателем.
 */
template <class value_type>
vector<value_type>::VectorIterator::VectorIterator() : curr_ptr_(nullptr) {}

/**
 * @brief Конструктор инициализирует итератор с заданным указателем.
 * @param ptr Указатель, с которым инициализируется итератор.
 */
template <class value_type>
vector<value_type>::VectorIterator::VectorIterator(iterator_pointer ptr)
    : curr_ptr_(ptr) {}

/**
 * @brief Разыменовывает итератор, чтобы вернуть значение в текущей позиции.
 * @return Ссылку на значение в текущей позиции.
 * @throws std::out_of_range Если итератор равен нулевому указателю.
 */
template <class value_type>
typename vector<value_type>::reference
vector<value_type>::VectorIterator::operator*() {
  if (curr_ptr_ != nullptr)
    return *curr_ptr_;
  else
    throw std::out_of_range("Dereferencing a nullptr iterator.");
}

/**
 * @brief Увеличивает итератор и возвращает итератор.
 * @return Ссылку на увеличенный итератор.
 */
template <class value_type>
typename vector<value_type>::VectorIterator &
vector<value_type>::VectorIterator::operator++() {
  if (curr_ptr_ != nullptr) ++curr_ptr_;
  return *this;
}

/**
 * @brief Уменьшает итератор и возвращает итератор.
 * @return Ссылку на уменьшенный итератор.
 */
template <class value_type>
typename vector<value_type>::VectorIterator &
vector<value_type>::VectorIterator::operator--() {
  if (curr_ptr_ != nullptr) --curr_ptr_;
  return *this;
}

/**
 * @brief Увеличивает итератор и возвращает его значение до увеличения.
 * @return Итератор до увеличения.
 */
template <class value_type>
typename vector<value_type>::VectorIterator
vector<value_type>::VectorIterator::operator++(int) {
  VectorIterator prev_copy(*this);
  ++curr_ptr_;
  return prev_copy;
}

/**
 * @brief Уменьшает итератор и возвращает его значение до уменьшения.
 * @return Итератор до уменьшения.
 */
template <class value_type>
typename vector<value_type>::VectorIterator
vector<value_type>::VectorIterator::operator--(int) {
  VectorIterator prev_copy(*this);
  --curr_ptr_;
  return prev_copy;
}

/**
 * @brief Возвращает новый итератор, сдвинутый на `n` позиций вперед.
 * @param n Количество позиций для сдвига вперед.
 * @return Новый итератор, сдвинутый на `n` позиций вперед.
 */
template <class value_type>
typename vector<value_type>::VectorIterator
vector<value_type>::VectorIterator::operator+(int n) const {
  VectorIterator copy(*this);
  copy.curr_ptr_ += n;
  return copy;
}

/**
 * @brief Возвращает новый итератор, сдвинутый на `n` позиций назад.
 * @param n Количество позиций для сдвига назад.
 * @return Новый итератор, сдвинутый на `n` позиций назад.
 */
template <class value_type>
typename vector<value_type>::VectorIterator
vector<value_type>::VectorIterator::operator-(int n) const {
  VectorIterator copy(*this);
  copy.curr_ptr_ -= n;
  return copy;
}

/**
 * @brief Сравнивает два итератора на равенство.
 * @param vector_iter Итератор для сравнения.
 * @return true, если итераторы равны, иначе false.
 */
template <class value_type>
bool vector<value_type>::VectorIterator::operator==(
    vector<value_type>::VectorIterator vector_iter) const {
  return curr_ptr_ == vector_iter.curr_ptr_;
}

/**
 * @brief Сравнивает два итератора на неравенство.
 * @param vector_iter Итератор для сравнения.
 * @return true, если итераторы не равны, иначе false.
 */
template <class value_type>
bool vector<value_type>::VectorIterator::operator!=(
    vector<value_type>::VectorIterator vector_iter) const {
  return curr_ptr_ != vector_iter.curr_ptr_;
}

/**
 * @brief Возвращает количество элементов между двумя итераторами.
 * @param other Другой итератор для вычитания.
 * @return Расстояние между двумя итераторами.
 */
template <class value_type>
ptrdiff_t vector<value_type>::VectorIterator::operator-(
    const VectorIterator &other) const {
  return curr_ptr_ - other.curr_ptr_;
}

/**
 * @brief Конструктор по умолчанию инициализирует константный итератор нулевым
 * указателем.
 */
template <class value_type>
vector<value_type>::VectorConstIterator::VectorConstIterator()
    : curr_ptr_(nullptr) {}

/**
 * @brief Конструктор инициализирует константный итератор с заданным указателем.
 * @param ptr Указатель, с которым инициализируется итератор.
 */
template <class value_type>
vector<value_type>::VectorConstIterator::VectorConstIterator(
    const_iterator_pointer ptr)
    : curr_ptr_(ptr) {}

/**
 * @brief Разыменовывает константный итератор, чтобы вернуть значение в текущей
 * позиции.
 * @return Константную ссылку на значение в текущей позиции.
 * @throws std::out_of_range Если итератор равен нулевому указателю.
 */
template <class value_type>
typename vector<value_type>::const_reference
vector<value_type>::VectorConstIterator::operator*() {
  if (curr_ptr_ != nullptr)
    return *curr_ptr_;
  else
    throw std::out_of_range("Dereferencing a nullptr iterator.");
}

/**
 * @brief Увеличивает константный итератор и возвращает итератор.
 * @return Ссылку на увеличенный итератор.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator &
vector<value_type>::VectorConstIterator::operator++() {
  if (curr_ptr_ != nullptr) ++curr_ptr_;
  return *this;
}

/**
 * @brief Уменьшает константный итератор и возвращает итератор.
 * @return Ссылку на уменьшенный итератор.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator &
vector<value_type>::VectorConstIterator::operator--() {
  if (curr_ptr_ != nullptr) --curr_ptr_;
  return *this;
}

/**
 * @brief Увеличивает константный итератор и возвращает его значение до
 * увеличения.
 * @return Итератор до увеличения.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator
vector<value_type>::VectorConstIterator::operator++(int) {
  VectorConstIterator prev_copy(*this);
  ++curr_ptr_;
  return prev_copy;
}

/**
 * @brief Уменьшает константный итератор и возвращает его значение до
 * уменьшения.
 * @return Итератор до уменьшения.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator
vector<value_type>::VectorConstIterator::operator--(int) {
  VectorConstIterator prev_copy(*this);
  --curr_ptr_;
  return prev_copy;
}

/**
 * @brief Сравнивает два константных итератора на равенство.
 * @param vector_iter Константный итератор для сравнения.
 * @return true, если итераторы равны, иначе false.
 */
template <class value_type>
bool vector<value_type>::VectorConstIterator::operator==(
    vector<value_type>::VectorConstIterator vector_iter) const {
  return curr_ptr_ == vector_iter.curr_ptr_;
}

/**
 * @brief Сравнивает два константных итератора на неравенство.
 * @param vector_iter Константный итератор для сравнения.
 * @return true, если итераторы не равны, иначе false.
 */
template <class value_type>
bool vector<value_type>::VectorConstIterator::operator!=(
    vector<value_type>::VectorConstIterator vector_iter) const {
  return curr_ptr_ != vector_iter.curr_ptr_;
}

/**
 * @brief Возвращает новый константный итератор, сдвинутый на `n` позиций
 * вперед.
 * @param n Количество позиций для сдвига вперед.
 * @return Новый константный итератор, сдвинутый на `n` позиций вперед.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator
vector<value_type>::VectorConstIterator::operator+(int n) const {
  VectorConstIterator copy(*this);
  copy.curr_ptr_ += n;
  return copy;
}

/**
 * @brief Возвращает новый константный итератор, сдвинутый на `n` позиций назад.
 * @param n Количество позиций для сдвига назад.
 * @return Новый константный итератор, сдвинутый на `n` позиций назад.
 */
template <class value_type>
typename vector<value_type>::VectorConstIterator
vector<value_type>::VectorConstIterator::operator-(int n) const {
  VectorConstIterator copy(*this);
  copy.curr_ptr_ -= n;
  return copy;
}

/**
 * @brief Возвращает количество элементов между двумя константными итераторами.
 * @param other Другой константный итератор для вычитания.
 * @return Расстояние между двумя константными итераторами.
 */
template <class value_type>
ptrdiff_t vector<value_type>::VectorConstIterator::operator-(
    const VectorConstIterator &other) const {
  return curr_ptr_ - other.curr_ptr_;
}
}  // namespace s21

#endif
