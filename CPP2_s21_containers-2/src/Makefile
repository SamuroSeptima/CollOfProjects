CC = g++
FLAGS = -Wall -Wextra -Werror -std=c++17 --coverage
FLAGS_TEST = -lgtest -pthread
SRC_DIR = containers
TESTS_DIR = tests
OBJ_DIR = build

SRC_FILES = $(wildcard $(SRC_DIR)/**/*.tpp)
TEST_FILES = $(wildcard $(TESTS_DIR)/**/*.cpp)

TEST_OBJ = $(patsubst $(TESTS_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(filter-out $(TESTS_DIR)/tests.cpp, $(TEST_FILES)))
MAIN_TEST = $(OBJ_DIR)/tests.o

EXCLUDE_TEST_DIR = '*tests/*'

EXECUTE_NAME = containers_test

all: build test gcov_report

prepare:
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(TESTS_DIR)/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c $< -o $@

build: prepare $(MAIN_TEST) $(TEST_OBJ)
	$(CC) $(FLAGS) $(MAIN_TEST) $(TEST_OBJ) -o $(EXECUTE_NAME) $(FLAGS_TEST)
	@echo "Проект был собран"

rebuild: clean build

test: build
	./$(EXECUTE_NAME)

gcov_report: build
	lcov -o coverage.info -c -d . --no-external --exclude $(EXCLUDE_TEST_DIR)
	genhtml -o report coverage.info
	rm -rf coverage.info
	@echo "Отчет о покрытии создан в директории report/index.html"

clean:
	rm -rf $(EXECUTE_NAME) $(OBJ_DIR) report
	rm -f *.gcda *.gcno coverage.info
	rm -f valgrind_report.txt

clang_format:
	find . -type f \( -name "*.cpp" -o -name "*.tpp" -o -name "*.h" \) -exec clang-format -i {} \;
	@echo "Код отформатирован с помощью clang-format"

clang_check:
	find . -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.tpp" \) -exec clang-format -n {} \;
	@echo "Clang проверка завершена"

.PHONY: all prepare test gcov_report clean clang_format clang_check build rebuild
