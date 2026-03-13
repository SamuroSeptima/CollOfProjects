#ifndef VECTOR_CPP
#define VECTOR_CPP

namespace s21 {

/**
 * @brief Конструктор по умолчанию.
 * Инициализирует пустой вектор.
 */
template <class value_type>
vector<value_type>::vector() : size_(0), capacity_(0), arr_(nullptr) {}

/**
 * @brief Конструктор с заданным количеством элементов.
 * @param n Количество элементов, которые будут вектором.
 * Создаёт вектор с n элементами, инициализированными значением по умолчанию.
 */
template <class value_type>
vector<value_type>::vector(size_type n)
    : size_(n), capacity_(n), arr_(n ? new value_type[n] : nullptr) {
  std::fill_n(arr_, n, value_type());
}

/**
 * @brief Конструктор с инициализатором списка.
 * @param items Список инициализации значениями для вектора.
 * Создаёт вектор, содержащий элементы из инициализатора.
 */
template <class value_type>
vector<value_type>::vector(std::initializer_list<value_type> const &items) {
  size_ = items.size();
  capacity_ = size_;
  arr_ = new value_type[size_];
  size_type i = 0;
  for (auto it = items.begin(); it != items.end(); it++) {
    arr_[i++] = *it;
  }
}

/**
 * @brief Конструктор копирования.
 * @param v Вектор, который копируется.
 * Создаёт новый вектор, являющийся копией вектора v.
 */
template <class value_type>
vector<value_type>::vector(const vector<value_type> &v) {
  if (v.arr_ != nullptr) {
    size_ = v.size_;
    capacity_ = v.capacity_;
    arr_ = new value_type[size_];
    for (size_t i = 0; i < size_; i++) {
      arr_[i] = v.arr_[i];
    }
  } else {
    arr_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }
}

// move
/**
 * @brief Конструктор перемещения.
 * @param v Вектор, который перемещается.
 * Перемещает данные из вектора v в новый вектор.
 */
template <class value_type>
vector<value_type>::vector(vector<value_type> &&v) {
  size_ = v.size_;
  capacity_ = v.capacity_;
  arr_ = v.arr_;
  v.arr_ = nullptr;
  v.size_ = 0;
  v.capacity_ = 0;
}

// destructor
/**
 * @brief Деструктор.
 * Освобождает память, занятую вектором.
 */
template <class value_type>
vector<value_type>::~vector() {
  delete[] arr_;
  size_ = 0;
  capacity_ = 0;
  arr_ = nullptr;
}

// move
/**
 * @brief Оператор перемещения.
 * @param v Вектор, который перемещается.
 * Перемещает данные из вектора v в текущий объект.
 * @return Возвращает ссылку на текущий объект.
 */
template <class value_type>
vector<value_type> &vector<value_type>::operator=(vector<value_type> &&v) {
  if (this != &v) {
    this->swap(v);
    delete[] v.arr_;
    v.size_ = 0;
    v.capacity_ = 0;
    v.arr_ = nullptr;
  }
  return *this;
}

/**
 * @brief Доступ к элементу по индексу с проверкой.
 * @param pos Индекс элемента.
 * @return Ссылка на элемент вектора.
 * @throw std::out_of_range Если индекс выходит за пределы.
 */
template <class value_type>
typename vector<value_type>::reference vector<value_type>::at(size_type pos) {
  if (pos >= size_) throw std::out_of_range("at");
  return *(arr_ + pos);
}

/**
 * @brief Доступ к элементу по индексу.
 * @param pos Индекс элемента.
 * @return Ссылка на элемент вектора.
 */
template <class value_type>
typename vector<value_type>::reference vector<value_type>::operator[](
    size_type pos) {
  return *(arr_ + pos);
}

/**
 * @brief Доступ к элементу по индексу (константная версия).
 * @param pos Индекс элемента.
 * @return Константная ссылка на элемент вектора.
 * @throw std::out_of_range Если индекс выходит за пределы.
 */
template <class value_type>
typename vector<value_type>::const_reference vector<value_type>::operator[](
    size_type pos) const {
  if (pos >= size_) {
    throw std::out_of_range("IndexError: Index out of range");
  }
  return arr_[pos];
}

/**
 * @brief Доступ к первому элементу.
 * @return Константная ссылка на первый элемент.
 * @throw std::out_of_range Если вектор пуст.
 */
template <class value_type>
typename vector<value_type>::const_reference vector<value_type>::front() const {
  if (!size_) {
    throw std::out_of_range("FrontError: vector is empty");
  }
  return arr_[0];
}

/**
 * @brief Доступ к последнему элементу.
 * @return Константная ссылка на последний элемент.
 * @throw std::out_of_range Если вектор пуст.
 */
template <class value_type>
typename vector<value_type>::const_reference vector<value_type>::back() const {
  if (!size_) {
    throw std::out_of_range("BackError: vector is empty");
  }
  return arr_[size_ - 1];
}

/**
 * @brief Получение указателя на массив данных.
 * @return Указатель на внутренний массив.
 */
template <class value_type>
value_type *vector<value_type>::data() {
  return arr_;
}

/**
 * @brief Получение итератора на начало вектора.
 * @return Итератор на начало вектора.
 */
template <class value_type>
typename vector<value_type>::iterator vector<value_type>::begin() {
  return vector<value_type>::iterator(arr_);
}

/**
 * @brief Получение итератора на конец вектора.
 * @return Итератор на конец вектора.
 */
template <class value_type>
typename vector<value_type>::iterator vector<value_type>::end() {
  return vector<value_type>::iterator(arr_ + size_);
}

/**
 * @brief Получение константного итератора на начало вектора.
 * @return Константный итератор на начало вектора.
 */
template <class value_type>
typename vector<value_type>::const_iterator vector<value_type>::cbegin() {
  return vector<value_type>::const_iterator(arr_);
}

/**
 * @brief Получение константного итератора на конец вектора.
 * @return Константный итератор на конец вектора.
 */
template <class value_type>
typename vector<value_type>::const_iterator vector<value_type>::cend() {
  return vector<value_type>::const_iterator(arr_ + size_);
}

/**
 * @brief Проверка на пустоту вектора.
 * @return true, если вектор пуст, иначе false.
 */
template <class value_type>
bool vector<value_type>::empty() {
  return size_ == 0;
}

/**
 * @brief Получение размера вектора.
 * @return Размер вектора.
 */
template <class value_type>
size_t vector<value_type>::size() {
  return size_;
}

/**
 * @brief Получение максимального размера вектора.
 * @return Максимальный размер вектора.
 */
template <class value_type>
size_t vector<value_type>::max_size() {
  return std::numeric_limits<std::size_t>::max() / sizeof(value_type);
}

/**
 * @brief Резервирование памяти для вектора.
 * @param size Новый размер памяти, которую следует зарезервировать.
 * @throw std::out_of_range Если запрашиваемый размер превышает максимальный.
 */
template <class value_type>
void vector<value_type>::reserve(size_t size) {
  if (size < capacity_) return;
  if (size > max_size()) {
    throw std::out_of_range("Too large size for a new capacity");
  }
  value_type *temp = new value_type[size];
  for (size_t i = 0; i < size_; i++) {
    temp[i] = arr_[i];
  }
  delete[] arr_;
  arr_ = temp;
  capacity_ = size;
}

/**
 * @brief Получение текущей ёмкости вектора.
 * @return Ёмкость вектора.
 */
template <class value_type>
size_t vector<value_type>::capacity() {
  return capacity_;
}

/**
 * @brief Сжатие вектора до его фактического размера.
 */
template <class value_type>
void vector<value_type>::shrink_to_fit() {
  value_type *temp = new value_type[size_];
  for (size_t i = 0; i < size_; i++) {
    temp[i] = arr_[i];
  }
  delete[] arr_;
  arr_ = temp;
  capacity_ = size_;
}

/**
 * @brief Очистка вектора.
 * Удаляет все элементы из вектора, но не меняет его ёмкость.
 */
template <class value_type>
void vector<value_type>::clear() {
  size_ = 0;
}

/**
 * @brief Вставка элемента в вектор.
 * @param pos Итератор, указывающий на позицию для вставки.
 * @param value Значение, которое вставляется.
 * @return Итератор, указывающий на вставленный элемент.
 * @throw std::out_of_range Если позиция вне диапазона вектора.
 */
template <class value_type>
typename vector<value_type>::iterator vector<value_type>::insert(
    vector<value_type>::iterator pos, const_reference value) {
  size_type idx = pos - begin();
  if (idx > size_) {
    throw std::out_of_range(
        "The insertion position is out of range of the vector "
        "memory");
  }
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  iterator new_pos = begin() + idx;
  for (iterator it = end(); it != new_pos; --it) {
    *it = *(it - 1);
  }
  *new_pos = value;
  ++size_;
  return new_pos;
}

/**
 * @brief Удаление элемента по итератору.
 * @param pos Итератор на элемент, который нужно удалить.
 * @throw std::out_of_range Если позиция вне диапазона вектора.
 */
template <class value_type>
void vector<value_type>::erase(vector<value_type>::iterator pos) {
  size_type position = pos - arr_;
  if (position > size_) {
    throw std::out_of_range("Index out of range");
  }
  for (iterator it = pos; it != end() - 1; ++it) {
    *it = *(it + 1);
  }
  --size_;
}

/**
 * @brief Добавление элемента в конец вектора.
 * @param value Значение, которое добавляется в конец.
 */
template <class value_type>
void vector<value_type>::push_back(const_reference value) {
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  arr_[size_++] = value;
}

/**
 * @brief Удаление последнего элемента из вектора.
 */
template <class value_type>
void vector<value_type>::pop_back() {
  if (size_ > 0) size_--;
}

/**
 * @brief Обмен содержимым двух векторов.
 * @param other Другой вектор, с которым происходит обмен.
 */
template <class value_type>
void vector<value_type>::swap(vector<value_type> &other) {
  std::swap(arr_, other.arr_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

/**
 * @brief Вставка нескольких элементов в вектор.
 * @param pos Итератор на позицию, где вставляются элементы.
 * @param args Список значений, которые вставляются.
 * @return Итератор на последний вставленный элемент.
 */
template <class value_type>
template <class... Args>
typename vector<value_type>::iterator vector<value_type>::insert_many(
    const_iterator pos, Args &&...args) {
  vector<value_type> temp{args...};
  iterator curr_pos = begin() + (pos - cbegin());
  for (size_t i = 0; i < temp.size(); ++i) {
    curr_pos = insert(curr_pos, temp[i]);
    ++curr_pos;
  }
  return curr_pos;
}

/**
 * @brief Вставка нескольких элементов в конец вектора.
 * @param args Список значений, которые вставляются.
 */
template <class value_type>
template <class... Args>
void vector<value_type>::insert_many_back(Args &&...args) {
  insert_many(cend(), args...);
}
}  // namespace s21
#endif
