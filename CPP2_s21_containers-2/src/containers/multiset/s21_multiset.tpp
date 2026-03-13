namespace s21 {

/**
 * @brief Вставляет элемент в мультимножество.
 * @param value Константная ссылка на значение, которое нужно вставить.
 * @return Итератор на вставленный элемент.
 */
template <class key_type>
typename multiset<key_type>::iterator multiset<key_type>::insert(
    const key_type &value) {
  return set<key_type>::insert_multiset(value);
}

/**
 * @brief Возвращает количество элементов, равных заданному ключу.
 * @param key Константная ссылка на ключ, который нужно подсчитать.
 * @return Количество элементов, равных ключу.
 */
template <class key_type>
size_t multiset<key_type>::count(const key_type &key) {
  size_t n = 0;
  auto it = set<key_type>::begin();
  while (it != set<key_type>::end()) {
    if (*it == key) {
      ++n;
    }
    ++it;
  }
  return n;
}

/**
 * @brief Возвращает диапазон элементов, равных заданному ключу.
 * @param key Константная ссылка на ключ, для которого нужно найти диапазон.
 * @return Пара итераторов: первый на начало диапазона, второй на конец.
 */
template <class key_type>
std::pair<typename multiset<key_type>::iterator,
          typename multiset<key_type>::iterator>
multiset<key_type>::equal_range(const key_type &key) {
  auto lower = lower_bound(key);
  auto upper = upper_bound(key);
  return {lower, upper};
}

/**
 * @brief Возвращает итератор на первый элемент, не меньший заданного ключа.
 * @param key Константная ссылка на ключ, для которого нужно найти нижнюю
 * границу.
 * @return Итератор на первый элемент, не меньший ключа.
 */
template <class key_type>
typename multiset<key_type>::iterator multiset<key_type>::lower_bound(
    const key_type &key) {
  auto it = set<key_type>::begin();
  while (it != set<key_type>::end() && *it < key) {
    ++it;
  }
  return it;
}

/**
 * @brief Возвращает итератор на первый элемент, больший заданного ключа.
 * @param key Константная ссылка на ключ, для которого нужно найти верхнюю
 * границу.
 * @return Итератор на первый элемент, больший ключа.
 */
template <class key_type>
typename multiset<key_type>::iterator multiset<key_type>::upper_bound(
    const key_type &key) {
  auto it = set<key_type>::begin();
  while (it != set<key_type>::end() && *it <= key) {
    ++it;
  }
  return it;
}

/**
 * @brief Вставляет несколько элементов в мультимножество.
 * @tparam Args Типы аргументов для вставки.
 * @param args Набор значений, которые нужно вставить.
 * @return Вектор пар: итератор на вставленный элемент и флаг успешной вставки.
 */
template <class key_type>
template <class... Args>
vector<std::pair<typename multiset<key_type>::iterator, bool>>
multiset<key_type>::insert_many(Args &&...args) {
  vector<std::pair<typename multiset<key_type>::iterator, bool>> vec;
  for (const auto &arg : {args...}) {
    std::pair<typename multiset<key_type>::iterator, bool> p;
    p.first = insert(arg);
    p.second = true;
    vec.push_back(p);
  }
  return vec;
}

}  // namespace s21