#include "../tests.h"

TEST(Vector, Default_EmptyVector) {
  s21::vector<int> s21_v;
  std::vector<int> std_v;

  EXPECT_TRUE(s21_v.empty());
  EXPECT_EQ(s21_v.empty(), std_v.empty());
  EXPECT_EQ(s21_v.size(), 0);
  EXPECT_EQ(std_v.size(), 0);
}

TEST(Vector, Size_PositiveSize) {
  size_t size = 5;
  s21::vector<int> s21_v(size);
  std::vector<int> std_v(size);

  EXPECT_FALSE(s21_v.empty());
  EXPECT_EQ(s21_v.empty(), std_v.empty());

  EXPECT_EQ(s21_v.size(), size);
  EXPECT_EQ(std_v.size(), size);

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(s21_v[i], std_v[i]);
  }
}

TEST(Vector, Size_ZeroSize) {
  size_t size = 0;
  s21::vector<int> s21_v(size);
  std::vector<int> std_v(size);

  EXPECT_TRUE(s21_v.empty());
  EXPECT_TRUE(std_v.empty());

  EXPECT_EQ(s21_v.size(), size);
  EXPECT_EQ(std_v.size(), size);

  EXPECT_EQ(std_v.empty(), s21_v.empty());
}

TEST(Vector, InitializerListr_EmptyListConstr) {
  s21::vector<int> s21_v = {};
  std::vector<int> std_v = {};
  size_t size = 0;

  EXPECT_TRUE(s21_v.empty());
  EXPECT_TRUE(std_v.empty());

  EXPECT_EQ(s21_v.size(), size);
  EXPECT_EQ(std_v.size(), size);

  EXPECT_EQ(std_v.empty(), s21_v.empty());
}

TEST(Vector, InitializerList_NonEmptyListConstr) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  std::vector<int> std_v = {1, 2, 3, 4, 5};
  size_t size = 5;

  EXPECT_FALSE(s21_v.empty());
  EXPECT_FALSE(std_v.empty());

  EXPECT_EQ(s21_v.size(), size);
  EXPECT_EQ(std_v.size(), size);

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(s21_v[i], std_v[i]);
  }
}

TEST(Vector, Copy_EmptyVector) {
  s21::vector<int> s21_v1;
  s21::vector<int> s21_v2(s21_v1);
  size_t size = 0;

  std::vector<int> std_v1;
  std::vector<int> std_v2(std_v1);

  EXPECT_TRUE(s21_v2.empty());
  EXPECT_TRUE(std_v2.empty());

  EXPECT_EQ(s21_v2.size(), size);
  EXPECT_EQ(std_v2.size(), size);
}

TEST(Vector, Copy_NonEmptyVector) {
  s21::vector<int> s21_v1 = {1, 2, 3};
  s21::vector<int> s21_v2(s21_v1);

  std::vector<int> std_v1 = {1, 2, 3};
  std::vector<int> std_v2(std_v1);
  size_t size = 3;

  EXPECT_EQ(s21_v1.size(), size);
  EXPECT_EQ(s21_v2.size(), s21_v1.size());
  EXPECT_EQ(std_v1.size(), size);
  EXPECT_EQ(std_v2.size(), std_v1.size());

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(s21_v2[i], s21_v1[i]);
  }

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(std_v2[i], std_v1[i]);
  }
}

TEST(Vector, Move_EmptyVector) {
  s21::vector<int> s21_v1;
  s21::vector<int> s21_v2(std::move(s21_v1));
  size_t size = 0;

  EXPECT_TRUE(s21_v2.empty());
  EXPECT_EQ(s21_v2.size(), size);
}

TEST(Vector, Move_NonEmptyVector) {
  s21::vector<int> s21_v1 = {1, 2, 3};
  s21::vector<int> s21_v2(std::move(s21_v1));
  size_t size = 3;

  EXPECT_EQ(s21_v2.size(), size);
  EXPECT_TRUE(s21_v1.empty());
}

TEST(Vector, Destructor_EmptyVector) {
  s21::vector<int>* s21_v =
      new s21::vector<int>();  // creation in heap with -new-
  delete s21_v;
}

TEST(Vector, Destructor_NonEmptyVector) {
  s21::vector<int>* s21_v = new s21::vector<int>{1, 2, 3};
  delete s21_v;
}

TEST(Vector, MoveAssignmentOperator_EmptyToEmpty) {
  s21::vector<int> s21_v1;
  s21::vector<int> s21_v2;

  std::vector<int> std_v1;
  std::vector<int> std_v2;
  size_t size = 0;

  s21_v2 = std::move(s21_v1);
  EXPECT_TRUE(s21_v2.empty());
  EXPECT_EQ(s21_v2.size(), size);

  std_v2 = std::move(std_v1);
  EXPECT_TRUE(std_v2.empty());
  EXPECT_EQ(std_v2.size(), size);
}

TEST(Vector, MoveAssignmentOperator_NonEmptyToEmpty) {
  s21::vector<int> s21_v1 = {1, 2, 3};
  s21::vector<int> s21_v2;

  std::vector<int> std_v1 = {1, 2, 3};
  std::vector<int> std_v2;
  size_t size = 3;

  s21_v2 = std::move(s21_v1);
  EXPECT_EQ(s21_v2.size(), size);
  EXPECT_TRUE(s21_v1.empty());

  std_v2 = std::move(std_v1);
  EXPECT_EQ(std_v2.size(), size);
  EXPECT_TRUE(std_v1.empty());
}

TEST(Vector, MoveAssignmentOperator_EmptyToNonEmpty) {
  s21::vector<int> s21_v1;
  s21::vector<int> s21_v2 = {4, 5, 6};

  std::vector<int> std_v1;
  std::vector<int> std_v2 = {4, 5, 6};
  size_t size = 0;

  s21_v2 = std::move(s21_v1);
  EXPECT_TRUE(s21_v1.empty());
  EXPECT_EQ(s21_v1.size(), size);

  std_v2 = std::move(std_v1);
  EXPECT_TRUE(std_v1.empty());
  EXPECT_EQ(std_v1.size(), size);
}

TEST(Vector, MoveAssignmentOperator_NonEmptyToNonEmpty) {
  s21::vector<int> s21_v1 = {1, 2, 3};
  s21::vector<int> s21_v2 = {4, 5, 6};

  std::vector<int> std_v1 = {1, 2, 3};
  std::vector<int> std_v2 = {4, 5, 6};
  size_t size = 3;

  s21_v2 = std::move(s21_v1);
  EXPECT_EQ(s21_v2.size(), size);
  EXPECT_TRUE(s21_v1.empty());

  std_v2 = std::move(std_v1);
  EXPECT_EQ(std_v2.size(), size);
  EXPECT_TRUE(std_v1.empty());
}

TEST(Vector, At_ValidIndex) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  std::vector<int> std_v = {1, 2, 3, 4, 5};
  size_t size = 5;

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(std_v.at(i), s21_v.at(i));
  }
}

TEST(Vector, At_InvalidIndex) {
  s21::vector<int> v = {1, 2, 3, 4, 5};
  EXPECT_THROW(v.at(5), std::out_of_range);
  EXPECT_THROW(v.at(10), std::out_of_range);
}

TEST(Vector, IndexOperator_ValidIndex) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  std::vector<int> std_v = {1, 2, 3, 4, 5};
  size_t size = 5;

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(std_v[i], s21_v[i]);
  }
}

TEST(Vector, ConstIndexOperator_ValidIndex) {
  const s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  const std::vector<int> std_v = {1, 2, 3, 4, 5};
  size_t size = 5;

  for (size_t i = 0; i < size; ++i) {
    EXPECT_EQ(std_v[i], s21_v[i]);
  }
}

TEST(Vector, ConstIndexOperator_InvalidIndex) {
  const s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  EXPECT_ANY_THROW(s21_v[5]);
  EXPECT_ANY_THROW(s21_v[10]);
}

TEST(Vector, Front_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  std::vector<int> std_v = {1, 2, 3, 4, 5};

  EXPECT_EQ(s21_v.front(), 1);
  EXPECT_EQ(std_v.front(), 1);
  EXPECT_EQ(s21_v.front(), std_v.front());
}

TEST(Vector, FrontConst_ValidVector) {
  const s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  EXPECT_EQ(s21_v.front(), 1);
}

TEST(Vector, FrontConst_EmptyVector) {
  const s21::vector<int> s21_v;

  EXPECT_THROW(s21_v.front(), std::out_of_range);
}

TEST(Vector, Back_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  std::vector<int> std_v = {1, 2, 3, 4, 5};

  EXPECT_EQ(s21_v.back(), 5);
  EXPECT_EQ(std_v.back(), 5);
  EXPECT_EQ(s21_v.back(), std_v.back());
}

TEST(Vector, BackConst_ValidVector) {
  const s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  EXPECT_EQ(s21_v.back(), 5);
}

TEST(Vector, BackConst_EmptyVector) {
  const s21::vector<int> s21_v;
  EXPECT_THROW(s21_v.back(), std::out_of_range);
}

TEST(Vector, Data_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  int* v_ptr = s21_v.data();
  EXPECT_EQ(*v_ptr, 1);

  *v_ptr = 10;
  EXPECT_EQ(s21_v[0], 10);
}

TEST(Vector, Data_EmptyVector) {
  s21::vector<int> s21_v;
  int* v_ptr = s21_v.data();

  EXPECT_EQ(v_ptr, nullptr);
}

TEST(Vector, Begin_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  s21::vector<int> std_v = {1, 2, 3, 4, 5};

  auto s21_it = s21_v.begin();
  auto std_it = std_v.begin();

  EXPECT_EQ(*s21_it, *std_it);

  *s21_it = 10;
  *std_it = 10;

  EXPECT_EQ(s21_v[0], 10);
  EXPECT_EQ(std_v[0], 10);
}

TEST(Vector, Begin_EmptyVector) {
  s21::vector<int> s21_v;
  auto s21_it = s21_v.begin();

  EXPECT_EQ(s21_it, s21_v.end());
}

TEST(Vector, End_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  size_t size = 5;

  auto s21_itEnd = s21_v.end();
  auto s21_itBegin = s21_v.begin();

  EXPECT_EQ(s21_itBegin + size, s21_itEnd);
}

TEST(Vector, End_EmptyVector) {
  s21::vector<int> s21_v;
  EXPECT_EQ(s21_v.end(), s21_v.begin());
}

TEST(Vector, CBegin_ValidVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  auto it = s21_v.cbegin();
  EXPECT_EQ(*it, 1);
}

TEST(Vector, CBegin_EmptyVector) {
  s21::vector<int> s21_v;
  auto s21_it = s21_v.cbegin();

  EXPECT_EQ(s21_it, s21_v.cend());
}

TEST(Vector, CEnd_ValidVector) {
  s21::vector<int> s21_v = {1, 2};
  auto s21_it = s21_v.cend();
  auto s21_beginIt = s21_v.cbegin();
  EXPECT_EQ(--s21_it, ++s21_beginIt);
}

TEST(Vector, CEnd_EmptyVector) {
  s21::vector<int> s21_v;
  auto s21_it = s21_v.cend();

  EXPECT_EQ(s21_it, s21_v.cbegin());
}

TEST(Vector, Empty_EmptyVector) {
  s21::vector<int> s21_v;
  EXPECT_TRUE(s21_v.empty());
}

TEST(Vector, Empty_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3};
  EXPECT_FALSE(s21_v.empty());
}

TEST(Vector, Size_EmptyVector) {
  s21::vector<int> s21_v;
  size_t size = 0;
  EXPECT_EQ(s21_v.size(), size);
}

TEST(Vector, Size_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3};
  size_t size = 3;
  EXPECT_EQ(s21_v.size(), size);
}

TEST(Vector, MaxSize_Empty) {
  s21::vector<int> s21_v;
  EXPECT_GT(s21_v.max_size(), 0);
}

TEST(Vector, Reserve_IncreaseCapacity) {
  s21::vector<int> s21_v;
  size_t initialCapacity = s21_v.capacity();
  size_t newCapacity = initialCapacity + 10;
  s21_v.reserve(newCapacity);
  EXPECT_GE(s21_v.capacity(), newCapacity);
}

TEST(Vector, Reserve_DecreaseCapacity) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  size_t initialCapacity = s21_v.capacity();
  size_t newCapacity = initialCapacity - 2;
  s21_v.reserve(newCapacity);

  EXPECT_LE(s21_v.capacity(), initialCapacity);
  EXPECT_GE(s21_v.capacity(), newCapacity);
}

TEST(Vector, Capacity_EmptyVector) {
  s21::vector<int> s21_v;

  EXPECT_GE(s21_v.capacity(), 0);
}

TEST(Vector, Capacity_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3};

  EXPECT_GE(s21_v.capacity(), s21_v.size());
}

TEST(Vector, ShrinkToFit_EmptyVector) {
  s21::vector<int> s21_v;
  s21_v.shrink_to_fit();

  EXPECT_GE(s21_v.capacity(), 0);
}

TEST(Vector, ShrinkToFit_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  size_t initialCapacity = s21_v.capacity();
  s21_v.pop_back();
  s21_v.shrink_to_fit();

  EXPECT_LE(s21_v.capacity(), s21_v.size());

  EXPECT_LE(s21_v.capacity(), initialCapacity);
}

TEST(Vector, Clear_EmptyVector) {
  s21::vector<int> s21_v;
  s21_v.clear();
  EXPECT_TRUE(s21_v.empty());
  EXPECT_EQ(s21_v.size(), 0);

  EXPECT_GE(s21_v.capacity(), 0);
}

TEST(Vector, Clear_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3, 4, 5};
  s21_v.clear();
  EXPECT_TRUE(s21_v.empty());
  EXPECT_EQ(s21_v.size(), 0);

  EXPECT_GE(s21_v.capacity(), 0);
}

TEST(Vector, Insert_Beginning) {
  s21::vector<int> s21_v = {2, 3, 4};
  auto s21_it = s21_v.insert(s21_v.begin(), 1);
  EXPECT_EQ(s21_v.size(), 4);
  EXPECT_EQ(s21_v[0], 1);
  EXPECT_EQ(*s21_it, 1);
}

TEST(Vector, Insert_Middle) {
  s21::vector<int> s21_v = {1, 3, 4};
  auto s21_it = s21_v.insert(++s21_v.begin(), 2);
  EXPECT_EQ(s21_v.size(), 4);
  EXPECT_EQ(s21_v[1], 2);
  EXPECT_EQ(*s21_it, 2);
}

TEST(Vector, Insert_End) {
  s21::vector<int> s21_v = {1, 2, 3};
  auto s21_it = s21_v.insert(s21_v.end(), 4);
  EXPECT_EQ(s21_v.size(), 4);
  EXPECT_EQ(s21_v[3], 4);
  EXPECT_EQ(*s21_it, 4);
}

TEST(Vector, Erase_Beginning) {
  s21::vector<int> s21_v = {1, 2, 3, 4};
  s21_v.erase(s21_v.begin());
  EXPECT_EQ(s21_v.size(), 3);
  EXPECT_EQ(s21_v[0], 2);
}

TEST(Vector, Erase_Middle) {
  s21::vector<int> s21_v = {1, 2, 3, 4};
  s21_v.erase(s21_v.begin()++);
  EXPECT_EQ(s21_v.size(), 3);
  EXPECT_EQ(s21_v[1], 3);
}

TEST(Vector, Erase_End) {
  s21::vector<int> s21_v = {1, 2, 3, 4};
  s21_v.erase(--s21_v.end());
  EXPECT_EQ(s21_v.size(), 3);
  EXPECT_EQ(s21_v[2], 3);
}

TEST(Vector, PushBack_EmptyVector) {
  s21::vector<int> s21_v;
  s21_v.push_back(1);
  EXPECT_EQ(s21_v.size(), 1);
  EXPECT_EQ(s21_v[0], 1);
}

TEST(Vector, PushBack_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3};
  s21_v.push_back(4);
  EXPECT_EQ(s21_v.size(), 4);
  EXPECT_EQ(s21_v[3], 4);
}

TEST(Vector, PopBack_NonEmptyVector) {
  s21::vector<int> s21_v = {1, 2, 3};
  s21_v.pop_back();
  EXPECT_EQ(s21_v.size(), 2);
  EXPECT_EQ(s21_v.back(), 2);
}

TEST(Vector, PopBack_EmptyVector) {
  s21::vector<int> s21_v;

  s21_v.pop_back();
  EXPECT_TRUE(s21_v.empty());
}

TEST(Vector, Swap_NonEmptyVectors) {
  s21::vector<int> s21_v1 = {1, 2, 3};
  s21::vector<int> v2 = {4, 5, 6};

  s21_v1.swap(v2);

  EXPECT_EQ(s21_v1.size(), 3);
  EXPECT_EQ(v2.size(), 3);

  EXPECT_EQ(s21_v1[0], 4);
  EXPECT_EQ(s21_v1[2], 6);

  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[2], 3);
}

TEST(Vector, Swap_EmptyAndNonEmptyVectors) {
  s21::vector<int> s21_v1;
  s21::vector<int> s21_v2 = {1, 2, 3};

  s21_v1.swap(s21_v2);

  EXPECT_EQ(s21_v1.size(), 3);
  EXPECT_FALSE(s21_v1.empty());
  EXPECT_EQ(s21_v2.size(), 0);
  EXPECT_TRUE(s21_v2.empty());
}

TEST(Vector, InsertMany) {
  s21::vector<int> s21_v = {1, 2, 3, 7, 8};
  s21::vector<int>::const_iterator pos = (s21_v.cbegin() + 3);
  size_t size = 8;

  s21_v.insert_many(pos, 4, 5, 6);

  EXPECT_EQ(s21_v.size(), size);

  EXPECT_EQ(s21_v[0], 1);
  EXPECT_EQ(s21_v[1], 2);
  EXPECT_EQ(s21_v[2], 3);
  EXPECT_EQ(s21_v[3], 4);
  EXPECT_EQ(s21_v[4], 5);
  EXPECT_EQ(s21_v[5], 6);
  EXPECT_EQ(s21_v[6], 7);
  EXPECT_EQ(s21_v[7], 8);
}

TEST(Vector, Insert_Many_Back) {
  s21::vector<int> s21_v = {1, 2, 3};
  size_t size = 6;

  s21_v.insert_many_back(4, 5, 6);

  EXPECT_EQ(s21_v.size(), size);

  EXPECT_EQ(s21_v[0], 1);
  EXPECT_EQ(s21_v[1], 2);
  EXPECT_EQ(s21_v[2], 3);
  EXPECT_EQ(s21_v[3], 4);
  EXPECT_EQ(s21_v[4], 5);
  EXPECT_EQ(s21_v[5], 6);
}