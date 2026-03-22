CXX=g++
OBJ=main

.PHONY: all clean

all: $(OBJ)

loader.o: inc/loader.cc
	$(CXX) -std=c++11 -c inc/loader.cc

main: loader.o main.cc
	$(CXX) -std=c++11 -o sobol main.cc loader.o -lbfd

clean:
	rm -f $(OBJ) *.o
