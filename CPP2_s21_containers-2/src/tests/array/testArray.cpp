#include <string>

#include "../tests.h"

// Проверка конструктора по умолчанию - создает массив заданного размера с
// нулевыми значениями
TEST(Array, Default_Constructor) {
  s21::array<int, 5> arr;

  EXPECT_EQ(arr.size(), 5);

  for (size_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arr[i], 0);
  }
}

// Проверка конструктора с инициализатором списка - создает массив с заданными
// значениями
TEST(Array, Init_List_Constructor) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};

  EXPECT_EQ(arr.size(), 5);

  for (size_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arr[i], static_cast<int>(i) + 1);
  }
}

// Проверка конструктора копирования - создает точную копию существующего
// массива
TEST(Array, Copy_Constructor) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  s21::array<int, 5> arrCopy(arr);

  EXPECT_EQ(arrCopy.size(), 5);

  for (size_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arrCopy[i], arr[i]);
  }
}

// Проверка конструктора перемещения - перемещает данные из одного массива в
// другой
TEST(Array, Move_Constructor) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  s21::array<int, 5> arrMoved(std::move(arr));

  EXPECT_EQ(arrMoved.size(), 5);

  for (size_t i = 0; i < arrMoved.size(); ++i) {
    EXPECT_EQ(arrMoved[i], static_cast<int>(i) + 1);
  }
}

// Проверка метода begin() - возвращает итератор на начало массива
TEST(Array, Begin) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  auto it = arr.begin();
  EXPECT_EQ(*it, 1);

  *it = 10;
  EXPECT_EQ(arr[0], 10);
}

// Проверка метода end() - возвращает итератор на конец массива
TEST(Array, End) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  auto it = arr.end();

  auto beginIt = arr.begin();
  EXPECT_EQ(it, beginIt + 5);
}

// Проверка метода cbegin() - возвращает константный итератор на начало массива
TEST(Array, CBegin) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  auto it = arr.cbegin();
  EXPECT_EQ(*it, 1);
}

// Проверка метода cend() - возвращает константный итератор на конец массива
TEST(Array, CEnd) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  auto it = arr.cend();

  auto beginIt = arr.cbegin();
  EXPECT_EQ(it, beginIt + 5);
}

// Проверка метода at() с корректным индексом - возвращает элемент по индексу
TEST(Array, At_ValidIndex) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.at(2);
  EXPECT_EQ(value, 3);
}

// Проверка метода at() с выходом за границы - должен выбрасывать исключение
TEST(Array, At_OutOfBounds) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};

  EXPECT_THROW(arr.at(10), std::out_of_range);
}

// Проверка метода at() для константного массива с корректным индексом
TEST(Array, ConstAt_ValidIndex) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.at(2);
  EXPECT_EQ(value, 3);
}

// Проверка метода at() для константного массива с выходом за границы
TEST(Array, ConstAt_OutOfBounds) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};

  EXPECT_THROW(arr.at(10), std::out_of_range);
}

// Проверка метода front() - возвращает первый элемент массива
TEST(Array, Front) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.front();
  EXPECT_EQ(value, 1);
}

// Проверка метода back() - возвращает последний элемент массива
TEST(Array, Back) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.back();
  EXPECT_EQ(value, 5);
}

// Проверка метода front() для константного массива
TEST(Array, ConstFront) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.front();
  EXPECT_EQ(value, 1);
}

// Проверка метода back() для константного массива
TEST(Array, ConstBack) {
  const s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  int value = arr.back();
  EXPECT_EQ(value, 5);
}

// Проверка метода empty() для непустого массива
TEST(Array, Empty_NonEmptyArray) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_FALSE(arr.empty());
}

// Проверка метода empty() для пустого массива
TEST(Array, Empty_EmptyArray) {
  s21::array<int, 0> arr;
  EXPECT_TRUE(arr.empty());
}

// Проверка метода size() для непустого массива
TEST(Array, Size_NonEmptyArray) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(arr.size(), 5);
}

// Проверка метода size() для пустого массива
TEST(Array, Size_EmptyArray) {
  s21::array<int, 0> arr;
  EXPECT_EQ(arr.size(), 0);
}

// Проверка метода max_size() - возвращает максимальный размер массива
TEST(Array, MaxSize) {
  s21::array<int, 5> arr;

  EXPECT_EQ(arr.max_size(), 5);
}

// Проверка метода swap() - обменивает содержимое двух массивов
TEST(Array, Swap) {
  s21::array<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr2 = {6, 7, 8, 9, 10};

  arr1.swap(arr2);

  for (size_t i = 0; i < arr1.size(); ++i) {
    EXPECT_EQ(arr1[i], static_cast<int>(i) + 6);
  }

  for (size_t i = 0; i < arr2.size(); ++i) {
    EXPECT_EQ(arr2[i], static_cast<int>(i) + 1);
  }
}

// Проверка метода fill() - заполняет массив заданным значением
TEST(Array, Fill) {
  s21::array<int, 5> arr;
  arr.fill(10);

  for (size_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arr[i], 10);
  }
}

// Проверка оператора присваивания копированием
TEST(Array, Copy_Assignment_Operator) {
  s21::array<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr2 = {6, 7, 8, 9, 10};

  arr1 = arr2;

  for (size_t i = 0; i < arr1.size(); ++i) {
    EXPECT_EQ(arr1[i], arr2[i]);
  }
}

// Проверка оператора присваивания перемещением
TEST(Array, Move_Assignment_Operator) {
  s21::array<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr2 = {6, 7, 8, 9, 10};

  arr1 = std::move(arr2);

  for (size_t i = 0; i < arr1.size(); ++i) {
    EXPECT_EQ(arr1[i], static_cast<int>(i) + 6);
  }
}

// Проверка оператора [] - доступ к элементам массива
TEST(Array, Operator_Bracket) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};

  for (size_t i = 0; i < arr.size(); ++i) {
    EXPECT_EQ(arr[i], static_cast<int>(i) + 1);
  }

  arr[2] = 10;
  EXPECT_EQ(arr[2], 10);
}

// Проверка работы с массивом строк
TEST(Array, String_Array) {
  s21::array<std::string, 3> arr = {"Hello", "World", "!"};
  EXPECT_EQ(arr[0], "Hello");
  EXPECT_EQ(arr[1], "World");
  EXPECT_EQ(arr[2], "!");
}

// Проверка работы с массивом чисел с плавающей точкой
TEST(Array, Double_Array) {
  s21::array<double, 4> arr = {1.1, 2.2, 3.3, 4.4};
  EXPECT_DOUBLE_EQ(arr[0], 1.1);
  EXPECT_DOUBLE_EQ(arr.back(), 4.4);
}

// Проверка арифметики итераторов
TEST(Array, Iterator_Arithmetic) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  auto it = arr.begin();

  EXPECT_EQ(*it, 1);
  it += 2;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  --it;
  EXPECT_EQ(*it, 3);
}

// Проверка обратного обхода массива
TEST(Array, Reverse_Iteration) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  std::string result;
  auto it = arr.end();
  while (it != arr.begin()) {
    --it;
    result += std::to_string(*it);
  }
  EXPECT_EQ(result, "54321");
}

// Проверка методов для константного массива
TEST(Array, Const_Array_Methods) {
  const s21::array<int, 3> arr = {1, 2, 3};
  EXPECT_EQ(arr.front(), 1);
  EXPECT_EQ(arr.back(), 3);
  EXPECT_EQ(arr.at(1), 2);

  auto it = arr.cbegin();
  EXPECT_EQ(*it, 1);
}

// Проверка работы с массивом нулевого размера
TEST(Array, Zero_Size_Array) {
  s21::array<int, 0> arr;
  EXPECT_TRUE(arr.empty());
  EXPECT_EQ(arr.size(), 0);
  EXPECT_EQ(arr.max_size(), 0);

  auto it = arr.begin();
  EXPECT_EQ(it, arr.end());
}

// Проверка метода fill() с разными типами данных
TEST(Array, Fill_With_Different_Values) {
  s21::array<std::string, 3> arr;
  arr.fill("test");
  for (const auto& str : arr) {
    EXPECT_EQ(str, "test");
  }
}

// Проверка метода swap() для массивов строк
TEST(Array, Swap_String_Arrays) {
  s21::array<std::string, 2> arr1 = {"Hello", "World"};
  s21::array<std::string, 2> arr2 = {"Goodbye", "Earth"};

  arr1.swap(arr2);
  EXPECT_EQ(arr1[0], "Goodbye");
  EXPECT_EQ(arr2[0], "Hello");
}

// Проверка операторов присваивания для больших массивов
TEST(Array, Large_Array_Assignment) {
  constexpr size_t size = 1000;
  s21::array<int, size> arr1;
  s21::array<int, size> arr2;

  for (size_t i = 0; i < size; ++i) {
    arr1[i] = static_cast<int>(i);
  }

  arr2 = arr1;
  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(arr2[i], static_cast<int>(i));
  }
}

struct ComplexType {
  int x;
  std::string str;
  bool operator==(const ComplexType& other) const {
    return x == other.x && str == other.str;
  }
};

// Проверка работы с пользовательским типом данных
TEST(Array, Complex_Data_Type) {
  s21::array<ComplexType, 2> arr;
  arr[0] = {1, "test1"};
  arr[1] = {2, "test2"};

  EXPECT_EQ(arr[0], (ComplexType{1, "test1"}));
  EXPECT_EQ(arr[1], (ComplexType{2, "test2"}));
}

// Проверка безопасности исключений
TEST(Array, Exception_Safety) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_THROW({ arr.at(5) = 10; }, std::out_of_range);

  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
}

// Проверка инициализации списками разного размера
TEST(Array, Initializer_List_Sizes) {
  s21::array<int, 5> arr1 = {1, 2, 3};
  EXPECT_EQ(arr1[0], 1);
  EXPECT_EQ(arr1[3], 0);

  s21::array<int, 3> arr2 = {1, 2, 3};
  EXPECT_EQ(arr2[2], 3);
}

// Детальная проверка семантики перемещения
TEST(Array, Move_Semantics) {
  s21::array<std::string, 3> arr1 = {"test1", "test2", "test3"};
  s21::array<std::string, 3> arr2;

  arr2 = std::move(arr1);
  EXPECT_EQ(arr2[0], "test1");
  EXPECT_EQ(arr2[1], "test2");
  EXPECT_EQ(arr2[2], "test3");
}