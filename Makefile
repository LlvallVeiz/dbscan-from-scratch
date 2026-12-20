CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude
LIB_SRC := src/dbscan.cpp src/metrics.cpp src/datasets.cpp src/kmeans.cpp

all: demo_bin sweep_bin test_bin

demo_bin: src/main.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@

sweep_bin: examples/sensitivity_sweep.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_bin: tests/test_dbscan.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: test_bin
	./test_bin

demo: demo_bin sweep_bin
	./demo_bin
	./sweep_bin

clean:
	rm -f demo_bin sweep_bin test_bin

.PHONY: all test demo clean
