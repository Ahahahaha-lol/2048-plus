CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC = $(wildcard src/*.cpp)

game: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o game

clean:
	rm -f game save.txt best.txt
