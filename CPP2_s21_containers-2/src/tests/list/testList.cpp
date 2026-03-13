#include "../tests.h"

TEST(List, Constructor_Default) {
  s21::list<int> our_list;
  std::list<int> std_list;

  EXPECT_EQ(our_list.empty(), std_list.empty());
  EXPECT_EQ(our_list.size(), std_list.size());

  EXPECT_THROW(our_list.front(), std::exception);
  EXPECT_THROW(our_list.back(), std::exception);
}

TEST(List, Constructor_EmptyState) {
  s21::list<int> our_list;

  EXPECT_TRUE(our_list.empty());
  EXPECT_EQ(our_list.size(), 0);

  EXPECT_NO_THROW(our_list.clear());
  EXPECT_NO_THROW(our_list.reverse());

  s21::list<int> empty_list;
  empty_list.reverse();
  EXPECT_TRUE(empty_list.empty());
}

TEST(List, Constructor_Size) {
  s21::list<int> our_list(5);
  EXPECT_EQ(our_list.size(), 5);

  auto it = our_list.cbegin();
  for (int i = 0; i < 5; ++i, ++it) {
    EXPECT_EQ(*it, 0);
  }

  our_list.push_back(10);
  EXPECT_EQ(our_list.size(), 6);
  EXPECT_EQ(our_list.back(), 10);
}

TEST(List, Constructor_InitializerList) {
  s21::list<int> our_list{1, 2, 3, 4, 5};
  std::list<int> std_list{1, 2, 3, 4, 5};

  EXPECT_EQ(our_list.size(), std_list.size());

  auto it_our = our_list.cbegin();
  auto it_std = std_list.cbegin();
  for (; it_our != our_list.cend() && it_std != std_list.cend();
       ++it_our, ++it_std) {
    EXPECT_EQ(*it_our, *it_std);
  }

  our_list.push_back(6);
  std_list.push_back(6);
  EXPECT_EQ(our_list.size(), std_list.size());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, Constructor_Copy) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21::list<int> our_copy(our_list);
  std::list<int> std_copy(std_list);

  EXPECT_EQ(our_copy.front(), std_copy.front());
  EXPECT_EQ(our_copy.back(), std_copy.back());
  EXPECT_EQ(our_copy.size(), std_copy.size());

  our_copy.push_back(4);
  std_copy.push_back(4);
  EXPECT_EQ(our_copy.size(), 4);
  EXPECT_EQ(std_copy.size(), 4);
  EXPECT_NE(our_list.size(), our_copy.size());
}

TEST(List, Constructor_Copy_2) {
  s21::list<int> original{10, 20, 30};
  s21::list<int> copy = original;

  EXPECT_EQ(original.size(), copy.size());

  auto it_orig = original.cbegin();
  auto it_copy = copy.cbegin();
  for (; it_orig != original.cend() && it_copy != copy.cend();
       ++it_orig, ++it_copy) {
    EXPECT_EQ(*it_orig, *it_copy);
  }

  copy.push_back(40);
  EXPECT_NE(original.size(), copy.size());
  EXPECT_EQ(original.back(), 30);
  EXPECT_EQ(copy.back(), 40);
}

TEST(List, Constructor_Move) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21::list<int> our_copy(std::move(our_list));
  std::list<int> std_copy(std::move(std_list));

  EXPECT_EQ(our_copy.front(), std_copy.front());
  EXPECT_EQ(our_copy.back(), std_copy.back());
  EXPECT_EQ(our_copy.size(), 3);
  EXPECT_EQ(std_copy.size(), 3);

  EXPECT_TRUE(our_list.empty());
  EXPECT_TRUE(std_list.empty());
}

TEST(List, Constructor_Move_2) {
  s21::list<int> original{1, 2, 3};
  s21::list<int> moved = std::move(original);

  EXPECT_TRUE(original.empty());
  EXPECT_EQ(original.size(), 0);

  EXPECT_EQ(moved.size(), 3);
  auto it_moved = moved.cbegin();
  EXPECT_EQ(*it_moved++, 1);
  EXPECT_EQ(*it_moved++, 2);
  EXPECT_EQ(*it_moved++, 3);

  original.push_back(4);
  EXPECT_EQ(original.size(), 1);
  EXPECT_EQ(moved.size(), 3);
}

TEST(List, Destructor) {
  s21::list<int>* our_list = new s21::list<int>{1, 2, 3};
  EXPECT_EQ(our_list->size(), 3);

  delete our_list;

  s21::list<int> new_list{4, 5, 6};
  EXPECT_EQ(new_list.size(), 3);
  new_list.clear();
  EXPECT_EQ(new_list.size(), 0);

  EXPECT_EQ(new_list.size(), 0);
}

TEST(List, Clear) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  EXPECT_EQ(our_list.size(), std_list.size());

  our_list.clear();
  std_list.clear();

  EXPECT_TRUE(our_list.empty());
  EXPECT_TRUE(std_list.empty());
  EXPECT_EQ(our_list.size(), 0);
  EXPECT_EQ(std_list.size(), 0);

  EXPECT_THROW(our_list.front(), std::exception);
  EXPECT_THROW(our_list.back(), std::exception);
}

TEST(List, Size) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};
  EXPECT_EQ(our_list.size(), std_list.size());
}

TEST(List, Reverse) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  our_list.reverse();
  std_list.reverse();

  EXPECT_EQ(our_list.size(), std_list.size());

  auto it_our = our_list.cbegin();
  auto it_std = std_list.cbegin();
  for (; it_our != our_list.cend() && it_std != std_list.cend();
       ++it_our, ++it_std) {
    EXPECT_EQ(*it_our, *it_std);
  }
}

TEST(List, Push_Front) {
  s21::list<int> our_list;
  std::list<int> std_list;

  our_list.push_front(1);
  std_list.push_front(1);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.push_front(2);
  std_list.push_front(2);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.push_front(3);
  std_list.push_front(3);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, Push_Back) {
  s21::list<int> our_list;
  std::list<int> std_list;
  our_list.push_back(1);
  std_list.push_back(1);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.push_back(2);
  std_list.push_back(2);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.push_back(3);
  std_list.push_back(3);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, Pop_Front) {
  s21::list<int> our_list;
  std::list<int> std_list;

  our_list.push_back(1);
  std_list.push_back(1);
  our_list.push_back(2);
  std_list.push_back(2);

  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.pop_front();
  std_list.pop_front();
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.pop_front();
  std_list.pop_front();
  EXPECT_TRUE(our_list.empty());
  EXPECT_TRUE(std_list.empty());
  EXPECT_THROW(our_list.front(), std::exception);
  EXPECT_THROW(our_list.back(), std::exception);
}

TEST(List, Pop_Back) {
  s21::list<int> our_list;
  std::list<int> std_list;
  our_list.push_back(1);
  std_list.push_back(1);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.push_back(2);
  std_list.push_back(2);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.push_back(3);
  std_list.push_back(3);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.pop_back();
  std_list.pop_back();
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, SizeAfterPushPop) {
  s21::list<int> our_list;
  std::list<int> std_list;

  EXPECT_EQ(our_list.size(), 0);
  EXPECT_EQ(std_list.size(), 0);

  our_list.push_back(1);
  std_list.push_back(1);
  EXPECT_EQ(our_list.size(), 1);
  EXPECT_EQ(std_list.size(), 1);

  our_list.push_front(2);
  std_list.push_front(2);
  EXPECT_EQ(our_list.size(), 2);
  EXPECT_EQ(std_list.size(), 2);

  our_list.pop_back();
  std_list.pop_back();
  EXPECT_EQ(our_list.size(), 1);
  EXPECT_EQ(std_list.size(), 1);

  our_list.pop_front();
  std_list.pop_front();
  EXPECT_EQ(our_list.size(), 0);
  EXPECT_EQ(std_list.size(), 0);
}

TEST(List, MultiplePushPop) {
  s21::list<int> our_list;
  std::list<int> std_list;

  our_list.push_back(1);
  std_list.push_back(1);
  our_list.push_front(2);
  std_list.push_front(2);
  our_list.push_back(3);
  std_list.push_back(3);

  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.pop_front();
  std_list.pop_front();
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.pop_back();
  std_list.pop_back();
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, SingleElement) {
  s21::list<int> our_list;
  std::list<int> std_list;

  our_list.push_back(1);
  std_list.push_back(1);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());

  our_list.pop_back();
  std_list.pop_back();
  EXPECT_TRUE(our_list.empty());
  EXPECT_TRUE(std_list.empty());
  EXPECT_THROW(our_list.front(), std::exception);
  EXPECT_THROW(our_list.back(), std::exception);
}

TEST(List, Iterator_Begin) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};
  s21::list<int>::iterator our_it;
  our_it = our_list.begin();
  std::list<int>::iterator std_it;
  std_it = std_list.begin();
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, Iterator_BeginPlusAndMinus) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};
  s21::list<int>::iterator our_it;
  our_it = our_list.begin();
  ++our_it;
  std::list<int>::iterator std_it;
  std_it = std_list.begin();
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  --our_it;
  --std_it;
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, Iterator_End_Last) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};
  s21::list<int>::iterator our_it;
  our_it = our_list.end();
  --our_it;
  std::list<int>::iterator std_it;
  std_it = std_list.end();
  --std_it;
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, Iterator_Traversal) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21::list<int>::iterator our_it = our_list.begin();
  std::list<int>::iterator std_it = std_list.begin();
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);

  --our_it;
  --std_it;
  EXPECT_EQ(*our_it, *std_it);
  --our_it;
  --std_it;
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, ConstIterator_Access) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21::list<int>::const_iterator our_const_it = our_list.cbegin();
  std::list<int>::const_iterator std_const_it = std_list.begin();

  EXPECT_EQ(*our_const_it, *std_const_it);
  ++our_const_it;
  ++std_const_it;
  EXPECT_EQ(*our_const_it, *std_const_it);
}

TEST(List, ConstIterator_ForwardBackward) {
  s21::list<int> our_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21::list<int>::const_iterator our_const_it = our_list.cbegin();
  std::list<int>::const_iterator std_const_it = std_list.begin();

  ++our_const_it;
  ++std_const_it;
  EXPECT_EQ(*our_const_it, *std_const_it);

  --our_const_it;
  --std_const_it;
  EXPECT_EQ(*our_const_it, *std_const_it);
}

TEST(List, Iterator_EmptyList) {
  s21::list<int> our_list;
  std::list<int> std_list;

  s21::list<int>::iterator our_it = our_list.begin();
  std::list<int>::iterator std_it = std_list.begin();

  EXPECT_EQ(our_it, our_list.end());
  EXPECT_EQ(std_it, std_list.end());
}

TEST(List, ConstIterator_EmptyList) {
  s21::list<int> our_list;
  std::list<int> std_list;

  s21::list<int>::const_iterator our_const_it = our_list.cbegin();
  std::list<int>::const_iterator std_const_it = std_list.begin();

  EXPECT_EQ(our_const_it, our_list.cend());
  EXPECT_EQ(std_const_it, std_list.end());
}

TEST(List, Insert) {
  s21::list<int> our_list;
  std::list<int> std_list;
  s21::list<int>::iterator our_it;
  our_it = our_list.begin();
  std::list<int>::iterator std_it;
  std_it = std_list.begin();
  our_list.insert(our_it, 5);
  std_list.insert(std_it, 5);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  our_list.insert(our_it, 7);
  std_list.insert(std_it, 7);
  our_list.insert(our_it, 9);
  std_list.insert(std_it, 9);
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, Erase) {
  s21::list<int> our_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};
  our_list.erase(++our_list.begin());
  std_list.erase(++std_list.begin());
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
  s21::list<int>::iterator our_it;
  our_it = our_list.begin();
  ++our_it;
  std::list<int>::iterator std_it;
  std_it = std_list.begin();
  ++std_it;
  EXPECT_EQ(our_list.front(), std_list.front());
  EXPECT_EQ(our_list.back(), std_list.back());
}

TEST(List, Splice) {
  s21::list<int> our_list_first = {1};
  s21::list<int> our_list_second = {2, 3, 4, 5};
  std::list<int> std_list_first = {1};
  std::list<int> std_list_second = {2, 3, 4, 5};
  s21::list<int> our_list_first2 = {1};
  s21::list<int> our_list_second2 = {2, 3, 4, 5};
  std::list<int> std_list_first2 = {1};
  std::list<int> std_list_second2 = {2, 3, 4, 5};
  s21::list<int>::const_iterator our_it = our_list_first.cbegin();
  std::list<int>::const_iterator std_it = std_list_first.cbegin();
  our_list_first.splice(our_it, our_list_second);
  std_list_first.splice(std_it, std_list_second);
  EXPECT_EQ(our_list_first.front(), std_list_first.front());
  EXPECT_EQ(our_list_first.back(), std_list_first.back());
  our_list_first.splice(++our_list_first2.cbegin(), our_list_second2);
  std_list_first.splice(++std_list_first2.cbegin(), std_list_second2);
  EXPECT_EQ(our_list_first2.front(), std_list_first2.front());
}

TEST(List, Merge) {
  s21::list<int> our_list_first = {1};
  s21::list<int> our_list_second = {2, 3, 4, 5};
  std::list<int> std_list_first = {1};
  std::list<int> std_list_second = {2, 3, 4, 5};
  our_list_first.merge(our_list_second);
  std_list_first.merge(std_list_second);
  EXPECT_EQ(our_list_first.front(), std_list_first.front());
  EXPECT_EQ(our_list_first.back(), std_list_first.back());
}

TEST(List, Unique) {
  s21::list<int> our_list = {1, 2, 2, 3};
  std::list<int> std_list = {1, 2, 2, 3};
  s21::list<int>::iterator our_it;
  std::list<int>::iterator std_it;
  our_list.unique();
  std_list.unique();
  our_it = our_list.begin();
  std_it = std_list.begin();
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, Sort) {
  s21::list<int> our_list = {2, 4, 1, 3, 5};
  std::list<int> std_list = {2, 4, 1, 3, 5};
  s21::list<int>::iterator our_it;
  std::list<int>::iterator std_it;
  our_list.sort();
  std_list.sort();
  our_it = our_list.begin();
  std_it = std_list.begin();
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
  ++our_it;
  ++std_it;
  EXPECT_EQ(*our_it, *std_it);
}

TEST(List, Insert_Many) {
  s21::list<int> our_list = {1, 2, 3, 4, 5};
  s21::list<int>::const_iterator our_it = our_list.cbegin();
  our_list.insert_many(our_it, 7, 8, 9);
  s21::list<int>::const_iterator our_it2 = our_list.cbegin();
  EXPECT_EQ(*our_it2, 7);
  ++our_it2;
  EXPECT_EQ(*our_it2, 8);
  ++our_it2;
  EXPECT_EQ(*our_it2, 9);
  ++our_it2;
  EXPECT_EQ(*our_it2, 1);
  ++our_it2;
  EXPECT_EQ(*our_it2, 2);
}

TEST(List, Insert_Many_Back) {
  s21::list<int> our_list = {1, 2, 3, 4, 5};
  s21::list<int>::iterator our_it;
  our_list.insert_many_back(7, 8, 9);
  our_it = our_list.end();
  --our_it;
  EXPECT_EQ(*our_it, 9);
  --our_it;
  EXPECT_EQ(*our_it, 8);
  --our_it;
  EXPECT_EQ(*our_it, 7);
  --our_it;
  EXPECT_EQ(*our_it, 5);
  --our_it;
  EXPECT_EQ(*our_it, 4);
}

TEST(List, Insert_Many_Front) {
  s21::list<int> our_list = {1, 2, 3, 4, 5};
  s21::list<int>::iterator our_it;
  our_list.insert_many_front(7, 8, 9);
  our_it = our_list.begin();
  EXPECT_EQ(*our_it, 9);
  ++our_it;
  EXPECT_EQ(*our_it, 8);
  ++our_it;
  EXPECT_EQ(*our_it, 7);
  ++our_it;
  EXPECT_EQ(*our_it, 1);
  ++our_it;
  EXPECT_EQ(*our_it, 2);
}

TEST(List, ConstIterator_Dereference_InvalidIterator) {
  s21::list<int> our_list;

  s21::list<int>::const_iterator invalid_it = our_list.cbegin();

  EXPECT_THROW(*invalid_it, std::runtime_error);
}

TEST(List, ConstIterator_PreDecrement) {
  s21::list<int> our_list = {1, 2, 3};

  s21::list<int>::const_iterator const_it = our_list.cend();

  const_it--;
  EXPECT_EQ(*const_it, 3);

  --const_it;
  EXPECT_EQ(*const_it, 2);

  --const_it;
  EXPECT_EQ(*const_it, 1);

  --const_it;
  EXPECT_THROW(*const_it, std::runtime_error);
}

TEST(List, ConstIterator_PostDecrement) {
  s21::list<int> our_list = {1, 2, 3};
  s21::list<int>::const_iterator const_it = our_list.cend();

  const_it--;
  EXPECT_EQ(*const_it, 3);

  const_it--;
  EXPECT_EQ(*const_it, 2);

  const_it--;
  EXPECT_EQ(*const_it, 1);

  const_it--;
  EXPECT_THROW(*const_it, std::runtime_error);
}

TEST(List, ConstIterator_Dereference) {
  s21::list<int> our_list = {1, 2, 3};
  s21::list<int>::const_iterator const_it = our_list.cbegin();

  EXPECT_EQ(*const_it, 1);

  ++const_it;
  EXPECT_EQ(*const_it, 2);

  ++const_it;
  EXPECT_EQ(*const_it, 3);

  ++const_it;
  EXPECT_THROW(*const_it, std::runtime_error);
}

TEST(List, Splice_AtBeginning) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1.splice(list1.cbegin(), list2);

  EXPECT_EQ(list1.size(), 6);
  EXPECT_TRUE(list2.empty());

  std::vector<int> expected = {4, 5, 6, 1, 2, 3};
  auto it = list1.cbegin();
  for (int val : expected) {
    EXPECT_EQ(*it, val);
    ++it;
  }
}

TEST(List, Splice_AtEnd) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1.splice(list1.cend(), list2);

  EXPECT_EQ(list1.size(), 6);
  EXPECT_TRUE(list2.empty());

  std::vector<int> expected = {1, 2, 3, 4, 5, 6};
  auto it = list1.cbegin();
  for (int val : expected) {
    EXPECT_EQ(*it, val);
    ++it;
  }
}

TEST(List, Splice_InMiddle) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  auto mid = list1.cbegin();
  ++mid;

  list1.splice(mid, list2);

  EXPECT_EQ(list1.size(), 6);
  EXPECT_TRUE(list2.empty());

  std::vector<int> expected = {1, 4, 5, 6, 2, 3};
  auto it = list1.cbegin();
  for (int val : expected) {
    EXPECT_EQ(*it, val);
    ++it;
  }
}

TEST(List, Splice_EmptyListIntoAnother) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2;
  list1.splice(list1.cbegin(), list2);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_TRUE(list2.empty());

  std::vector<int> expected = {1, 2, 3};
  auto it = list1.cbegin();
  for (int val : expected) {
    EXPECT_EQ(*it, val);
    ++it;
  }
}

TEST(List, Splice_IntoEmptyList) {
  s21::list<int> list1;
  s21::list<int> list2 = {4, 5, 6};

  list1.splice(list1.cbegin(), list2);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_TRUE(list2.empty());

  std::vector<int> expected = {4, 5, 6};
  auto it = list1.cbegin();
  for (int val : expected) {
    EXPECT_EQ(*it, val);
    ++it;
  }
}

TEST(List, Swap_EmptyLists) {
  s21::list<int> list1;
  s21::list<int> list2;

  list1.swap(list2);

  EXPECT_TRUE(list1.empty());
  EXPECT_TRUE(list2.empty());
}

TEST(List, Swap_OneEmptyList) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2;

  list1.swap(list2);

  EXPECT_EQ(list1.size(), 0);
  EXPECT_TRUE(list2.size() > 0);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 3);
}

TEST(List, Swap_ListsWithElements) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1.swap(list2);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_EQ(list2.size(), 3);
  EXPECT_EQ(list1.front(), 4);
  EXPECT_EQ(list1.back(), 6);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 3);
}

TEST(List, Swap_SameList) {
  s21::list<int> list1 = {1, 2, 3};

  list1.swap(list1);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_EQ(list1.front(), 1);
  EXPECT_EQ(list1.back(), 3);
}
