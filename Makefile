CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude

SRC := $(wildcard src/*.cpp)
OBJ := $(SRC:.cpp=.o)
TARGET := scheduler_sim

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Example: make run WORKLOAD=workloads/workload_mixed.csv QUANTUM=4
run: $(TARGET)
	./$(TARGET) $(WORKLOAD) $(QUANTUM)

clean:
	rm -f src/*.o $(TARGET)
	rm -rf results
