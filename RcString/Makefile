CC = g++
CFLAGS = -g -Wall -pedantic
TARGET = myprogram.out
OBJS = TestRcString.o RcString.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.cpp RcString.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	clear && valgrind --leak-check=full ./$(TARGET)

clean:
	rm -f $(TARGET) *.o vgcore.*

.PHONY: run clean
