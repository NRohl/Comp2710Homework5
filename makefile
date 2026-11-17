CC=g++
all: main.o
	$(CC) -std=c++20 main.o

main: main.o $(DEPS)
	$(CC) -c -std=c++20 main.cpp

clean: 
	rm *.o *.out
