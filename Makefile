CC = gcc
AR = ar

CFLAGS = -Wall -Wextra -Iinclude

TARGET = build/libfileutils.a
OBJ = build/file_utils.o
SRC = src/file_utils.c
HEADER = include/file_utils.h

.PHONY: all clean

all: $(TARGET)

$(OBJ): $(SRC) $(HEADER) | build
	$(CC) $(CFLAGS) -c $< -o $@

build: 
	mkdir -p build

$(TARGET): $(OBJ)
	$(AR) rcs $@ $^

clean:
	rm -f $(OBJ) $(TARGET)
