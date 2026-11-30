# ---------- COMPILERS ----------

CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude -O2

SAN_CXX := $(shell brew --prefix llvm@22)/bin/clang++

SAN_FLAGS := -std=c++20 -Wall -Wextra -Iinclude \
             -O1 -g -fno-omit-frame-pointer \
             -fsanitize=address,undefined \
             -fno-sanitize-recover=all


# ---------- SFML ----------

SFML_PATH := $(shell brew --prefix sfml)

SFML_CFLAGS := -I$(SFML_PATH)/include

SFML_LIBS := -L$(SFML_PATH)/lib \
             -lsfml-graphics \
             -lsfml-window \
             -lsfml-system


# ---------- FILES ----------

SRC := src/main.cpp
APP := main

TEST_SRC := tests/test_HashTable.cpp \
            tests/test_BinaryTree.cpp \
			tests/test_Histogram.cpp

TEST_BIN := tests_run

SAN_APP := main_asan
SAN_TEST_BIN := tests_asan

HEADERS := $(wildcard include/*.hpp)

GTEST_FLAGS := $(shell pkg-config --cflags --libs gtest_main)


# ---------- DEFAULT BUILD ----------

all: $(APP)

$(APP): $(SRC) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) \
	$(SRC) -o $@ $(SFML_LIBS)

run: $(APP)
	./$(APP)


# ---------- TESTS ----------

$(TEST_BIN): $(TEST_SRC) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) $(TEST_SRC) $(GTEST_FLAGS) -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)


# ---------- ASAN + UBSAN ----------

$(SAN_APP): $(SRC) $(HEADERS) Makefile
	$(SAN_CXX) $(SAN_FLAGS) $(SFML_CFLAGS) \
	$(SRC) -o $@ $(SFML_LIBS)

$(SAN_TEST_BIN): $(TEST_SRC) $(HEADERS) Makefile
	$(SAN_CXX) $(SAN_FLAGS) \
	$(TEST_SRC) $(GTEST_FLAGS) -o $@

asan: $(SAN_APP)
	./$(SAN_APP)

asan-test: $(SAN_TEST_BIN)
	./$(SAN_TEST_BIN)


# ---------- STATIC ANALYZER ----------

ANALYZE_FLAGS := --analyze \
	-Xanalyzer -analyzer-checker=cplusplus.NewDeleteLeaks \
	-Xanalyzer -analyzer-output=text

analyze:
	$(CXX) -std=c++20 -Wall -Wextra -Iinclude \
	$(SFML_CFLAGS) $(ANALYZE_FLAGS) $(SRC)

analyze-test:
	$(CXX) -std=c++20 -Wall -Wextra -Iinclude \
	$(ANALYZE_FLAGS) $(GTEST_FLAGS) $(TEST_SRC)


# ---------- LEAKS ----------

leaks:
	$(CXX) -std=c++20 -Wall -Wextra -Iinclude \
	-O0 -g $(SFML_CFLAGS) $(SRC) \
	-o $(APP) $(SFML_LIBS)
	MallocStackLogging=1 leaks --atExit -- ./$(APP)

leaks-test:
	$(CXX) -std=c++20 -Wall -Wextra -Iinclude \
	-O0 -g $(TEST_SRC) $(GTEST_FLAGS) -o $(TEST_BIN)
	MallocStackLogging=1 leaks --atExit -- ./$(TEST_BIN)

# ---------- BENCHMARK ----------

BENCH_SRC := src/benchmark.cpp
BENCH_BIN := benchmark_run

$(BENCH_BIN): $(BENCH_SRC) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) $(BENCH_SRC) -o $@

benchmark: $(BENCH_BIN)
	./$(BENCH_BIN)

# ---------- CLEAN ----------

clean:
	rm -f $(APP) $(TEST_BIN) $(SAN_APP) $(SAN_TEST_BIN)


# ---------- PHONY ----------

.PHONY: all run test asan asan-test \
        analyze analyze-test leaks leaks-test clean