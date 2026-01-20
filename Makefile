CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
TARGET = kucharze
SOURCES = kucharze.c
HEADERS = kucharze.h



$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
