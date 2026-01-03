CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = todo
SRC = src/todo.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
