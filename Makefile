CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -I src
SRC      := $(shell find src -name '*.cpp')
TARGET   := bin/programa

$(TARGET): $(SRC)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)