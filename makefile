CC = g++
CFLAGS = -std=c++11
TARGET = a.out
OBJ = main.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

$(OBJ): main.cpp
	$(CC) $(CFLAGS) -c main.cpp -o $(OBJ)

clean:
	rm -f *.o *.out