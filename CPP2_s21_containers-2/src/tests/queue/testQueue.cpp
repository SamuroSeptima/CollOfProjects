#include "../tests.h"

TEST(Queue, Default) {
  s21::queue<int> s21_q1;
  s21::queue<double> s21_q2;
  std::queue<int> std_q1;
  std::queue<double> std_q2;

  EXPECT_EQ(s21_q1.empty(), true);
  EXPECT_EQ(s21_q2.empty(), true);
  EXPECT_EQ(std_q1.empty(), true);
  EXPECT_EQ(std_q2.empty(), true);
}

TEST(Queue, Initializer_EmptyList) {
  s21::queue<int> s21_q1 = {};
  std::queue<int> std_q1 = {};
  size_t size = 0;

  EXPECT_EQ(s21_q1.empty(), true);
  EXPECT_EQ(s21_q1.size(), size);
  EXPECT_EQ(std_q1.empty(), true);
  EXPECT_EQ(std_q1.size(), size);
}

TEST(Queue, Initializer_NonEmptyList) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  size_t size = 3;
  EXPECT_EQ(s21_q1.size(), size);
}

TEST(Queue, Copy_NonEmpty) {
  s21::queue<int> s21_q11 = {0, 1, 2};
  s21::queue<int> s21_q12(s21_q11);
  size_t size = 3;

  EXPECT_EQ(s21_q12.size(), size);
  EXPECT_EQ(s21_q12.front(), 0);
  EXPECT_EQ(s21_q12.back(), 2);
}

TEST(Queue, Copy_Empty) {
  s21::queue<int> s21_q11 = {};
  s21::queue<int> s21_q12(s21_q11);
  size_t size = 0;

  EXPECT_EQ(s21_q12.size(), size);
  EXPECT_ANY_THROW(s21_q12.front());
}

TEST(Queue, Constructor_Move) {
  s21::queue<int> s21_queue = {1, 2, 3};
  s21::queue<int> s21_move(std::move(s21_queue));
  std::queue<int> std_queue;
  std_queue.push(1);
  std_queue.push(2);
  std_queue.push(3);
  std::queue<int> std_move(std::move(std_queue));
  EXPECT_EQ(s21_move.front(), std_move.front());
  EXPECT_EQ(s21_move.back(), std_move.back());
  EXPECT_EQ(s21_queue.empty(), std_queue.empty());
}

TEST(Queue, Move_NonEmpty) {
  s21::queue<int> s21_q11 = {1, 2, 3};
  s21::queue<int> s21_q12(std::move(s21_q11));
  EXPECT_EQ(s21_q12.empty(), false);
  EXPECT_EQ(s21_q11.empty(), true);
}

TEST(Queue, Move_Empty) {
  s21::queue<int> s21_q11 = {};
  s21::queue<int> s21_q12(std::move(s21_q11));
  EXPECT_EQ(s21_q12.empty(), true);
  EXPECT_EQ(s21_q11.empty(), true);
}

TEST(Queue, Operator_eq) {
  s21::queue<int> s21_q11 = {1, 2, 3};
  s21::queue<int> s21_q12;
  s21_q12 = std::move(s21_q11);
  size_t size = 3;
  EXPECT_EQ(s21_q12.size(), size);
}

// element access

TEST(Queue, Front) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  EXPECT_EQ(s21_q1.front(), 1);
}

TEST(Queue, Front_Empty) {
  s21::queue<int> s21_q1;
  EXPECT_THROW(s21_q1.front(), std::out_of_range);
}

TEST(Queue, Front_OrigAndS21) {
  s21::queue<int> s21_q_int = {1, 2, 3};
  std::queue<int> std_q_int;
  std_q_int.push(1);
  std_q_int.push(2);
  std_q_int.push(3);
  s21::queue<double> s21_q_double = {1.1f, 2.1f, 3.1f};
  std::queue<double> std_q_double;
  std_q_double.push(1.1f);
  std_q_double.push(2.1f);
  std_q_double.push(3.1f);
  s21::queue<std::string> s21_queue_string = {"abc", "def", "ghf"};
  std::queue<std::string> std_queue_string;
  std_queue_string.push("abc");
  std_queue_string.push("def");
  std_queue_string.push("ghf");
  EXPECT_EQ(s21_q_int.front(), s21_q_int.front());
  EXPECT_EQ(s21_q_double.front(), std_q_double.front());
  EXPECT_EQ(s21_queue_string.front(), std_queue_string.front());
}

TEST(Queue, Back) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  EXPECT_EQ(s21_q1.back(), 3);
}

TEST(Queue, Back_Empty) {
  s21::queue<int> s21_q1;
  EXPECT_THROW(s21_q1.back(), std::out_of_range);
}

TEST(Queue, Back_OrigAndS21) {
  s21::queue<int> s21_q_int = {1, 2, 3};
  std::queue<int> std_q_int;
  std_q_int.push(1);
  std_q_int.push(2);
  std_q_int.push(3);
  s21::queue<double> s21_q_double = {1.1f, 2.1f, 3.1f};
  std::queue<double> std_q_double;
  std_q_double.push(1.1f);
  std_q_double.push(2.1f);
  std_q_double.push(3.1f);
  s21::queue<std::string> s21_queue_string = {"abc", "def", "ghf"};
  std::queue<std::string> std_queue_string;
  std_queue_string.push("abc");
  std_queue_string.push("def");
  std_queue_string.push("ghf");
  EXPECT_EQ(s21_q_int.back(), s21_q_int.back());
  EXPECT_EQ(s21_q_double.back(), std_q_double.back());
  EXPECT_EQ(s21_queue_string.back(), std_queue_string.back());
}

TEST(Queue, Empty) {
  s21::queue<int> s21_q11 = {1, 2, 3};
  s21::queue<int> s21_q12;
  EXPECT_EQ(s21_q11.empty(), 0);
  EXPECT_EQ(s21_q12.empty(), 1);
}

TEST(Queue, Size) {
  s21::queue<int> s21_q11 = {1, 2, 3};
  s21::queue<int> s21_q12;
  EXPECT_EQ(s21_q11.size(), 3);
  EXPECT_EQ(s21_q12.size(), 0);
}

// modifiers

TEST(Queue, Push) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  s21_q1.push(7);
  EXPECT_EQ(s21_q1.size(), 4);
  EXPECT_EQ(s21_q1.back(), 7);
}

TEST(Queue, Push_Empty) {
  s21::queue<int> s21_q1;
  s21_q1.push(7);
  EXPECT_EQ(s21_q1.empty(), 0);
  EXPECT_EQ(s21_q1.size(), 1);
}

TEST(Queue, Pop) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  s21_q1.pop();
  EXPECT_EQ(s21_q1.front(), 2);
}

TEST(Queue, Pop_Empty) {
  s21::queue<int> s21_q1;
  EXPECT_THROW(s21_q1.pop(), std::out_of_range);
}

TEST(Queue, Swap) {
  s21::queue<int> s21_q11 = {1, 2, 3};
  s21::queue<int> s21_q12;

  EXPECT_EQ(s21_q11.empty(), 0);
  EXPECT_EQ(s21_q12.empty(), 1);

  s21_q11.swap(s21_q12);

  EXPECT_EQ(s21_q11.empty(), 1);
  EXPECT_EQ(s21_q12.empty(), 0);
}

TEST(Queue, Insert_Many_Back) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  s21_q1.insert_many_back(4, 5, 6);

  EXPECT_EQ(s21_q1.size(), 6);
  EXPECT_EQ(s21_q1.back(), 6);
}
