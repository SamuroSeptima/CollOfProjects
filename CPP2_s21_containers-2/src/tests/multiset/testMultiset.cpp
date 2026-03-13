#include "../tests.h"

TEST(multiset, allcase) {
  s21::multiset<int> my_multiset;
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  my_multiset.insert(10);
  EXPECT_EQ(my_multiset.size(), 10);
  auto it = my_multiset.begin();
  my_multiset.erase(it);
  EXPECT_EQ(my_multiset.size(), 9);
  it = my_multiset.begin();
  EXPECT_EQ(*it, 10);
  my_multiset.erase(it);
  EXPECT_EQ(my_multiset.size(), 8);
  my_multiset.insert_many(11, 12, 13);
  EXPECT_EQ(my_multiset.size(), 11);
  EXPECT_EQ(*my_multiset.find(12), 12);
}
TEST(MultisetTest, Constructor_Default) {
  s21::multiset<int> my_multiset;
  EXPECT_TRUE(my_multiset.empty());
}
//
TEST(MultisetTest, Constructor_Initializer) {
  s21::multiset<int> my_multiset = {10, 20, 10, 30, 10};
  EXPECT_EQ(my_multiset.size(), 5);
  EXPECT_EQ(my_multiset.count(10), 3);
  EXPECT_EQ(my_multiset.count(20), 1);
  EXPECT_EQ(my_multiset.count(30), 1);
}

// // Тест на вставку элементов
TEST(MultisetTest, Insert) {
  s21::multiset<int> my_multiset;
  my_multiset.insert(10);
  my_multiset.insert(20);
  my_multiset.insert(10);

  EXPECT_EQ(my_multiset.size(), 3);
  EXPECT_EQ(my_multiset.count(10), 2);
  EXPECT_EQ(my_multiset.count(20), 1);
}
//
// Тест на диапазон значений
TEST(MultisetTest, EqualRange) {
  s21::multiset<int> my_multiset = {10, 20, 10, 30, 20};
  auto range = my_multiset.equal_range(10);

  std::vector<int> values;
  for (auto it = range.first; it != range.second; ++it) {
    values.push_back(*it);
  }

  ASSERT_EQ(values.size(), 2);
  EXPECT_EQ(values[0], 10);
  EXPECT_EQ(values[1], 10);
}
//
// // Тесты на нижнюю границу
TEST(MultisetTest, LowerBound) {
  s21::multiset<int> my_multiset = {10, 20, 10, 30};

  auto it = my_multiset.lower_bound(20);
  ASSERT_NE(it, my_multiset.end());
  EXPECT_EQ(*it, 20);

  it = my_multiset.lower_bound(15);
  ASSERT_NE(it, my_multiset.end());
  EXPECT_EQ(*it, 20);

  it = my_multiset.lower_bound(5);
  ASSERT_NE(it, my_multiset.end());
  EXPECT_EQ(*it, 10);

  it = my_multiset.lower_bound(35);
  EXPECT_EQ(it, my_multiset.end());
}
//
// // Тесты на верхнюю границу
TEST(MultisetTest, UpperBound) {
  s21::multiset<int> my_multiset = {10, 20, 10, 30};

  auto it = my_multiset.upper_bound(20);
  ASSERT_NE(it, my_multiset.end());
  EXPECT_EQ(*it, 30);

  it = my_multiset.upper_bound(15);
  ASSERT_NE(it, my_multiset.end());
  EXPECT_EQ(*it, 20);

  it = my_multiset.upper_bound(30);
  EXPECT_EQ(it, my_multiset.end());
}
//
// // Тесты на массовую вставку
TEST(MultisetTest, InsertMany) {
  s21::multiset<int> my_multiset;
  auto results = my_multiset.insert_many(10, 20, 10, 30, 40);

  EXPECT_EQ(my_multiset.count(10), 2);
  EXPECT_EQ(my_multiset.count(20), 1);
  EXPECT_EQ(my_multiset.count(30), 1);
  EXPECT_EQ(my_multiset.count(40), 1);

  ASSERT_EQ(results.size(), 5);
  for (const auto& res : results) {
    EXPECT_TRUE(res.second);  // Вставка всегда должна быть успешной
  }
}
//
// // Тест на пустоту
TEST(MultisetTest, EmptyCheck) {
  s21::multiset<int> my_multiset;
  EXPECT_TRUE(my_multiset.empty());

  my_multiset.insert(10);
  EXPECT_FALSE(my_multiset.empty());
}
//
// // Тест на копирование
TEST(MultisetTest, CopyConstructor) {
  s21::multiset<int> original = {10, 20, 10};
  s21::multiset<int> copy = original;

  EXPECT_EQ(copy.size(), original.size());
  EXPECT_EQ(copy.count(10), original.count(10));
  EXPECT_EQ(copy.count(20), original.count(20));
}
//
// // Тест на перемещение
TEST(MultisetTest, MoveConstructor) {
  s21::multiset<int> original = {10, 20, 10};
  s21::multiset<int> moved = std::move(original);

  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(moved.count(10), 2);
  EXPECT_EQ(moved.count(20), 1);
  EXPECT_TRUE(original.empty());
}
