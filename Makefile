.PHONY: all help

CORE_SRC := 
CORE_I := -I.
CXX := g++
CXX_FLAGS := -O3 -march=native -funroll-loops -flto -s -std=c++23
CXX_DEBUG := -g3 -Wall

all: help

lcg: ## Build the LCG Algorithm
	mkdir -p build
	$(CXX) $(CORE_I) $(CORE_SRC) $(CXX_FLAGS) LCG.cpp -o build/lcg

lcg-debug: ## Build the debug version of LCG Algorithm
	mkdir -p build
	$(CXX) $(CORE_I) $(CORE_SRC) $(CXX_DEBUG) LCG.cpp -o build/lcg-debug

ellen: ## Build the Ellen Algorithm
	mkdir -p build
	$(CXX) $(CORE_I) $(CORE_SRC) $(CXX_FLAGS) Ellen.cpp -o build/ellen

ellen-debug: ## Build the debug version of Ellen Algorithm
	mkdir -p build
	$(CXX) $(CORE_I) $(CORE_SRC) $(CXX_DEBUG) Ellen.cpp -o build/ellen-debug

help: ## Show this menu
	@grep -E '^[a-z.A-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | sort | awk 'BEGIN {FS = ":.*?## "}; {printf "\033[36m%-30s\033[0m %s\n", $$1, $$2}'
