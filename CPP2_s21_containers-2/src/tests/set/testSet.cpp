#include "../tests.h"

TEST(Set, Default) {
  s21::set<char> my_set;
  std::set<char> orig_set;
  EXPECT_EQ(my_set.empty(), orig_set.empty());
  EXPECT_EQ(my_set.size(), orig_set.size());
}

TEST(Set, Initializer_List) {
  s21::set<int> my_set = {1, 2, 3, 4};
  std::set<int> orig_set = {1, 2, 3, 4};
  EXPECT_EQ(my_set.size(), orig_set.size());
  auto my_it = my_set.begin();
  auto orig_it = orig_set.begin();
  for (; my_it != my_set.end(); ++my_it, ++orig_it) {
    EXPECT_EQ(*my_it, *orig_it);
  }
}

TEST(Set, Empty) {
  s21::set<char> my_set = {};
  std::set<char> orig_set = {};
  EXPECT_EQ(my_set.size(), orig_set.size());
  auto my_it = my_set.begin();
  auto orig_it = orig_set.begin();
  for (; my_it != my_set.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE(*orig_it == *my_it);
  }
}

TEST(Set, Copy) {
  s21::set<std::string> my_set = {"alpha", "beta", "gamma"};
  s21::set<std::string> my_copy = my_set;
  EXPECT_EQ(my_set.size(), my_copy.size());
  auto my_it = my_set.begin();
  auto copy_it = my_copy.begin();
  for (; my_it != my_set.end(); ++my_it, ++copy_it) {
    EXPECT_EQ(*my_it, *copy_it);
  }
}

TEST(Set, Move) {
  s21::set<float> my_set = {3.14f, 2.71f};
  s21::set<float> my_moved = std::move(my_set);
  EXPECT_TRUE(my_set.empty());
  EXPECT_EQ(my_moved.size(), 2);
  EXPECT_EQ(*my_moved.begin(), 2.71f);
}

TEST(Set, Begin_End) {
  s21::set<int> my_set = {10, 20, 30};
  std::set<int> orig_set = {10, 20, 30};
  auto my_it = my_set.begin();
  auto orig_it = orig_set.begin();
  for (; my_it != my_set.end(); ++my_it, ++orig_it) {
    EXPECT_EQ(*my_it, *orig_it);
  }
}

TEST(Set, Iterators) {
  s21::set<std::string> my_set = {"I'm", "tired", "of", "doing"};
  std::set<std::string> orig_set = {"I'm", "tired", "of", "doing"};
  auto my_it = my_set.begin();
  auto orig_it = orig_set.begin();
  EXPECT_TRUE(*orig_it == *my_it);
  my_it = my_set.end();
  orig_it = orig_set.end();
  --my_it;
  --orig_it;
  EXPECT_TRUE(*orig_it == *my_it);
}

TEST(Set, Empty_And_Size) {
  s21::set<char> my_set;
  std::set<char> orig_set;
  EXPECT_TRUE(my_set.empty());
  my_set.insert('a');
  orig_set.insert('a');
  EXPECT_EQ(my_set.empty(), orig_set.empty());
  EXPECT_EQ(my_set.size(), orig_set.size());
}

TEST(Set, Insert) {
  s21::set<int> my_set;
  std::set<int> orig_set;
  auto my_result = my_set.insert(42);
  auto orig_result = orig_set.insert(42);
  EXPECT_EQ(my_result.second, orig_result.second);
  EXPECT_EQ(*my_result.first, *orig_result.first);
}

TEST(Set, Erase) {
  s21::set<int> my_set = {1, 2, 3, 4};
  std::set<int> orig_set = {1, 2, 3, 4};
  my_set.erase(my_set.begin());
  orig_set.erase(orig_set.begin());
  EXPECT_EQ(my_set.size(), orig_set.size());
  auto my_it = my_set.begin();
  auto orig_it = orig_set.begin();
  for (; my_it != my_set.end(); ++my_it, ++orig_it) {
    EXPECT_EQ(*my_it, *orig_it);
  }
}

TEST(Set, Swap) {
  s21::set<int> my_set = {1, 2};
  s21::set<int> other_set = {3, 4, 5};
  my_set.swap(other_set);
  EXPECT_EQ(my_set.size(), 3);
  EXPECT_EQ(other_set.size(), 2);
  EXPECT_EQ(*my_set.begin(), 3);
  EXPECT_EQ(*other_set.begin(), 1);
}

TEST(Set, Merge) {
  s21::set<int> my_set = {1, 2};
  s21::set<int> other_set = {3, 4};
  my_set.merge(other_set);
  std::set<int> expected_set = {1, 2, 3, 4};
  auto my_it = my_set.begin();
  auto expected_it = expected_set.begin();
  for (; my_it != my_set.end(); ++my_it, ++expected_it) {
    EXPECT_EQ(*my_it, *expected_it);
  }
  EXPECT_TRUE(other_set.empty());
}

TEST(Set, Find) {
  s21::set<std::string> my_set = {"cat", "dog", "bird"};
  auto it = my_set.find("dog");
  EXPECT_EQ(*it, "dog");
}

TEST(Set, Contains) {
  s21::set<double> my_set = {1.1, 2.2, 3.3};
  EXPECT_TRUE(my_set.contains(2.2));
  EXPECT_FALSE(my_set.contains(4.4));
}

TEST(Set, Empty_Default) {
  s21::set<int> my_set;
  EXPECT_TRUE(my_set.empty());
  EXPECT_EQ(my_set.size(), 0);
}

TEST(Set, Insert_Duplicate) {
  s21::set<int> my_set;
  std::set<int> orig_set;
  my_set.insert(10);
  orig_set.insert(10);
  auto my_result = my_set.insert(10);
  auto orig_result = orig_set.insert(10);
  EXPECT_FALSE(my_result.second);
  EXPECT_FALSE(orig_result.second);
  EXPECT_EQ(my_set.size(), orig_set.size());
}

TEST(Set, Copy_Assignment) {
  s21::set<int> my_set = {1, 2, 3};
  s21::set<int> my_copy;
  my_copy = my_set;
  EXPECT_EQ(my_set.size(), my_copy.size());
  auto my_it = my_set.begin();
  auto copy_it = my_copy.begin();
  for (; my_it != my_set.end(); ++my_it, ++copy_it) {
    EXPECT_EQ(*my_it, *copy_it);
  }
}

TEST(Set, Move_Assignment) {
  s21::set<int> my_set = {1, 2, 3};
  s21::set<int> my_moved;
  my_moved = std::move(my_set);
  EXPECT_TRUE(my_set.empty());
  EXPECT_EQ(my_moved.size(), 3);
}

TEST(Set, Contains_Not_Found) {
  s21::set<int> my_set = {10, 20, 30};
  EXPECT_FALSE(my_set.contains(40));
}

TEST(Set, Clear_Set) {
  s21::set<char> my_empty_set;
  std::set<char> orig_empty_set;
  my_empty_set.clear();
  orig_empty_set.clear();
  EXPECT_EQ(my_empty_set.empty(), orig_empty_set.empty());
  EXPECT_EQ(my_empty_set.size(), orig_empty_set.size());
  my_empty_set.insert('a');
  orig_empty_set.insert('b');
  EXPECT_EQ(my_empty_set.empty(), orig_empty_set.empty());
  EXPECT_EQ(my_empty_set.size(), orig_empty_set.size());
  my_empty_set.clear();
  orig_empty_set.clear();
  EXPECT_EQ(my_empty_set.empty(), orig_empty_set.empty());
  EXPECT_EQ(my_empty_set.size(), orig_empty_set.size());
}

TEST(Set, Capacity_Set) {
  s21::set<char> my_empty_set;
  std::set<char> orig_empty_set;
  EXPECT_EQ(my_empty_set.empty(), orig_empty_set.empty());
  EXPECT_EQ(my_empty_set.size(), orig_empty_set.size());
  my_empty_set.insert('b');
  orig_empty_set.insert('c');
  EXPECT_EQ(my_empty_set.empty(), orig_empty_set.empty());
  EXPECT_EQ(my_empty_set.size(), orig_empty_set.size());
}