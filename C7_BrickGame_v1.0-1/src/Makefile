# Makefile abalonem - Petrakov Egor

# Компилятор и флаги компиляции
CC = gcc
CFLAGS = -g -Wall -Wextra -std=c11

# Директории с исходниками для backend и frontend
BACKEND_GAME_DIR = brick_game/tetris
FRONTEND_GAME_DIR = gui/cli
GAMELOOP_GAME_DIR = gameloop

GENERAL_INCLUDE_DIR = general/include
GAME_INCLUDE_DIR = gameloop/include

# Директории с заголовочными файлами
INCLUDE_HEADER_DIRS = $(BACKEND_GAME_DIR)/include $(FRONTEND_GAME_DIR)/include $(GENERAL_INCLUDE_DIR) $(GAME_INCLUDE_DIR)

# Флаги для подключения заголовочных файлов
INCLUDES = $(foreach dir, $(INCLUDE_HEADER_DIRS), -I$(dir))

# Директории с исходными файлами функций для backend и frontend
BACKEND_FUNCTIONS_DIR = $(BACKEND_GAME_DIR)/functions
FRONTEND_FUNCTIONS_DIR = $(FRONTEND_GAME_DIR)/functions

# Директории для объектных файлов (сборки) backend и frontend
BACKEND_BUILD_DIR = $(BACKEND_GAME_DIR)/build
FRONTEND_BUILD_DIR = $(FRONTEND_GAME_DIR)/build
GAME_BUILD_DIR = $(GAMELOOP_GAME_DIR)/build

# Директория с тестами
TESTS_DIRECTORY = $(BACKEND_GAME_DIR)/tests
TESTS_BUILD_DIR = $(TESTS_DIRECTORY)/build

# Директория с шаблонами фигур для игры
FIGURES_PATTERNS_DIR = figures

# Название исполняемого файла игры
TARGET = tetris

# Название библиотеки
LIBRARY = libtetris.a

# Исходные .c файлы для backend и frontend
BACKEND_SOURCES = $(wildcard $(BACKEND_FUNCTIONS_DIR)/*.c)
FRONTEND_SOURCES = $(wildcard $(FRONTEND_FUNCTIONS_DIR)/*.c)
TEST_SOURCES = $(wildcard $(TESTS_DIRECTORY)/*.c)
GAME_SOURCE = $(GAMELOOP_GAME_DIR)/tetris.c

# Объектные .o файлы для backend и frontend
BACKEND_OBJECTS = $(patsubst $(BACKEND_FUNCTIONS_DIR)/%.c, $(BACKEND_BUILD_DIR)/%.o, $(BACKEND_SOURCES))
FRONTEND_OBJECTS = $(patsubst $(FRONTEND_FUNCTIONS_DIR)/%.c, $(FRONTEND_BUILD_DIR)/%.o, $(FRONTEND_SOURCES))
TEST_OBJECTS = $(patsubst $(TESTS_DIRECTORY)/%.c, $(TESTS_BUILD_DIR)/%.o, $(TEST_SOURCES))
GAME_OBJECT = $(GAME_BUILD_DIR)/tetris.o

# Директория для установки игры 
INSTALL_DIR = /home/user/mygame

# Директории для архивации
DIST_DIRS = brick_game gui figures general dvi gameloop

# Valgrind флаги
VALGRIND_FLAGS = --tool=memcheck --leak-check=yes --leak-check=full --show-leak-kinds=all --track-origins=yes -s

SHELL_UNIX_NAME = $(shell uname -s)

CONST_SHELL_LINUX_NAME = Linux
CONST_SHELL_DARWIN_NAME = Darwin

GCOV_REPORT_FLAGS = -fprofile-arcs -ftest-coverage

ifeq ($(SHELL_UNIX_NAME),$(CONST_SHELL_LINUX_NAME))
	LDFLAGS=-lcheck -lsubunit -lrt -lpthread -lm
	OPEN_CM=xdg-open
endif
ifeq ($(SHELL_UNIX_NAME),$(CONST_SHELL_DARWIN_NAME))
	LDFLAGS=-lcheck -lpthread -lm
	OPEN_CM=open
endif

# Базовая цель - сборка всего проекта
all: $(TARGET)

# Создание директорий сборки для backend и frontend
$(BACKEND_BUILD_DIR):
	mkdir -p $(BACKEND_BUILD_DIR)

$(FRONTEND_BUILD_DIR):
	mkdir -p $(FRONTEND_BUILD_DIR)

$(TESTS_BUILD_DIR):
	mkdir -p $(TESTS_BUILD_DIR)

$(GAME_BUILD_DIR):
	mkdir -p $(GAME_BUILD_DIR)

# Создание библиотеки для backend
$(LIBRARY): $(BACKEND_OBJECTS)
	ar rcs $@ $(BACKEND_OBJECTS)

# Компиляция исходных файлов backend в объектные файлы
$(BACKEND_BUILD_DIR)/%.o: $(BACKEND_FUNCTIONS_DIR)/%.c | $(BACKEND_BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция исходных файлов frontend в объектные файлы
$(FRONTEND_BUILD_DIR)/%.o: $(FRONTEND_FUNCTIONS_DIR)/%.c | $(FRONTEND_BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Компиляция исходного файла игры в объектный файл
$(GAME_OBJECT): $(GAME_SOURCE) | $(GAME_BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TESTS_BUILD_DIR)/%.o: $(TESTS_DIRECTORY)/%.c | $(TESTS_BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Сборка исполняемого файла игры и линковка с библиотекой ncurses
$(TARGET): $(LIBRARY) $(FRONTEND_OBJECTS) $(GAME_OBJECT)
	$(CC) $(CFLAGS) $(INCLUDES) $(GAME_OBJECT) $(LIBRARY) $(FRONTEND_OBJECTS) -lncurses -o $@

# Установка игры в заданную директорию
install: $(TARGET)
	mkdir -p $(INSTALL_DIR)
	cp $(TARGET) $(INSTALL_DIR)
	cp -r $(FIGURES_PATTERNS_DIR) $(INSTALL_DIR)

# Запуск игры из текущей директории
run: $(TARGET)
	./$(TARGET)

# Запуск установленной игры
rinstall:
	$(INSTALL_DIR)/$(TARGET)

# Деинсталляция игры
uninstall:
	rm -rf $(INSTALL_DIR)
	@echo "Program successfully uninstalled"

# Создание документации с помощью Doxygen
dvi:
	doxygen dvi/Doxyfile

# Создание архива с игрой
dist: clean
	mkdir -p dist/tetris
	cp -r $(DIST_DIRS) dist/tetris
	cp Makefile .clang-format dist/tetris
	tar -czvf tetris.tar.gz -C dist tetris
	rm -rf dist
	@echo "Архив успешно создан: tetris.tar.gz"

# Запуск тестов
test: $(LIBRARY) $(TEST_OBJECTS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(TEST_OBJECTS) $(LIBRARY)  $(LDFLAGS)
	./$@

# Создание отчета покрытия кода с помощью gcov
gcov_report: $(TEST_SOURCES) $(BACKEND_SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) $(GCOV_REPORT_FLAGS) $(TEST_SOURCES) $(BACKEND_SOURCES) $(LDFLAGS) -o report.out
	./report.out
	lcov -t "gcov_report" -o Coverage_Report.info -c -d .
	genhtml -o ./report Coverage_Report.info
	rm -rf *.dSYM *.gcda *.gcno gcov* report.out Coverage_Report.info

# Очистка всех артефактов сборки и временных файлов
clean: clean_tetris clean_tests clean_dvi clean_dist
	@echo "Cleaned..."

# Очистка артефактов сборки и временных файлов игры
clean_tetris:
	rm -f $(LIBRARY) $(BACKEND_BUILD_DIR)/*.o $(FRONTEND_BUILD_DIR)/*.o $(TARGET) $(GAME_BUILD_DIR)/*.o

# Очистка файлов тестирования
clean_tests:
	rm -rf *.dSYM *.gcda *.gcno gcov* report $(TESTS_BUILD_DIR)/*.o test report.out Coverage_Report.info

# Очистка документации
clean_dvi:
	rm -rf dvi/gen/html dvi/gen/latex

# Очистка артефактов архивации
clean_dist:
	rm -rf dist tetris.tar.gz

# Полная пересборка проекта
rebuild: clean all

# Запуск тестов с Valgrind
valgrind_test: $(LIBRARY) $(TEST_OBJECTS)
	$(CC) $(CFLAGS) $(INCLUDES) -o test $(TEST_OBJECTS) $(LIBRARY) $(LDFLAGS)
	valgrind $(VALGRIND_FLAGS) ./test

# Сlang проверка на стили
clang_check:
	find . -iname '*.h' -o -iname '*.c' | xargs clang-format -n -style=file:.clang-format

clang_format:
	find . -iname '*.h' -o -iname '*.c' | xargs clang-format -i -style=file:.clang-format

# Зависимости, если у проверяемого чего-то не будет
dependencies:
	sudo apt install -y libncurses5-dev check lcov valgrind doxygen graphviz tar clang-format make

# Фиктивные цели для make
.PHONY: all install run uninstall dvi dist test valgrind_test valgrind gcov_report clean clean_tetris clean_tests clean_dvi clean_dist rebuild clang_check clang_format dependencies
