# Makefile for Stock Order Book System

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I src
TARGET = orderbook
TEST_TARGET = test_orderbook
SRCDIR = src
TESTDIR = tests
BUILDDIR = build

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
TEST_SOURCES = $(wildcard $(TESTDIR)/*.cpp) $(filter-out $(SRCDIR)/main.cpp, $(SOURCES))

# Object files
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
TEST_OBJECTS = $(TEST_SOURCES:%.cpp=$(BUILDDIR)/%.o)

# Default target
all: $(TARGET)

# Create build directory
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Build main executable
$(TARGET): $(OBJECTS) | $(BUILDDIR)
	$(CXX) $(OBJECTS) -o $(BUILDDIR)/$(TARGET)

# Build test executable
$(TEST_TARGET): $(TEST_OBJECTS) | $(BUILDDIR)
	$(CXX) $(TEST_OBJECTS) -o $(BUILDDIR)/$(TEST_TARGET)

# Compile source files
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/%.o: $(TESTDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the program
run: $(TARGET)
	./$(BUILDDIR)/$(TARGET)

# Run tests
test: $(TEST_TARGET)
	./$(BUILDDIR)/$(TEST_TARGET)

# Clean build files
clean:
	rm -rf $(BUILDDIR)

# Install dependencies (for visualization)
install-deps:
	pip install -r visualization/requirements.txt

# Generate test data
generate-data: $(TARGET)
	./$(BUILDDIR)/$(TARGET) --generate-data

.PHONY: all clean run test install-deps generate-data
