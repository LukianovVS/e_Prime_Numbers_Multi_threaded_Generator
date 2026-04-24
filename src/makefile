CXX = g++
CXXFLAGS = -std=c++17 -pthread
TARGET = prime_numbers
SRC = main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET) Result.txt Thread1.txt Thread2.txt

.PHONY: clean