CC = g++
CFLAGS = -g -Wall -pedantic
TARGET = myprogram.out
OBJS = TestMatrix.o Matrix.o MatrixExceptions.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.cpp Matrix.h MatrixExceptions.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	clear && valgrind --leak-check=full ./$(TARGET)

clean:
	rm -f $(TARGET) *.o vgcore.*

.PHONY: run clean
