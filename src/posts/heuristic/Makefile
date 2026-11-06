CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS  :=

SRC_DIR   := src
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/heuristic

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean flags

all: $(TARGET) compile_flags.txt

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

# keep clangd in sync with CXXFLAGS (one flag per line)
compile_flags.txt: Makefile
	@printf '%s\n' $(CXXFLAGS) > $@

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)
