CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic

SRC = menu.cpp FIFO.cpp SJF.cpp PSJF.cpp RR.cpp
OBJ = $(SRC:.cpp=.o)

all: menu

menu: $(OBJ)
	$(CXX) $(CXXFLAGS) -o menu $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o menu