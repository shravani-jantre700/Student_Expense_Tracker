CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -Iinclude -MMD -MP
LDFLAGS = -lm

CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 -Iinclude

SRC = src/main.c src/expense.c src/validation.c src/file_handler.c src/budget_report.c
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

TARGET = expense_tracker

TEST_SRC = tests/test_expense.cpp tests/test_validation.cpp tests/test_budget_report.cpp
TEST_OBJ = $(filter-out src/main.o,$(OBJ))

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

test: $(TEST_SRC) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $(TEST_SRC) $(TEST_OBJ) -lgtest -lgtest_main -pthread $(LDFLAGS) -o tests/test_runner
	./tests/test_runner

clean:
	rm -f $(OBJ) $(DEP) $(TARGET) tests/test_runner

-include $(DEP)