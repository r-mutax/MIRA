CXX = g++-13
AR  = ar

CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -Wno-missing-field-initializers -g -MMD -MP
CPPFLAGS += -Iinclude

TARGET    := libmira.a
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/obj
TEST_DIR  := $(BUILD_DIR)/tests

SRC := $(shell find src -name '*.cpp' 2>/dev/null | sort)
OBJ := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRC))

TEST_SRCS := $(sort $(wildcard tests/test_*.cpp))
TEST_BINS := $(patsubst tests/%.cpp,$(TEST_DIR)/%,$(TEST_SRCS))

DEPS := $(OBJ:.o=.d) $(TEST_BINS:=.d)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJ)
	rm -f $@
	$(AR) rcs $@ $(OBJ)

$(OBJ_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST_DIR)/%: tests/%.cpp $(TARGET)
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(TARGET) -o $@

test: $(TEST_BINS)
	@set -e; \
	for bin in $(TEST_BINS); do \
		echo "[RUN ] $$bin"; \
		./$$bin; \
		echo "[PASS] $$bin"; \
	done

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)
