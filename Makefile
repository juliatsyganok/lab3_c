CC = gcc
CFLAGS = -Wall

TARGET = program

all: $(TARGET)

$(TARGET): main.o deicstra.o
	$(CC) main.o deicstra.o -o $(TARGET)

main.o: main.c tree.h
	$(CC) $(CFLAGS) -c main.c

deicstra.o: deicstra.c tree.h
	$(CC) $(CFLAGS) -c deicstra.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)