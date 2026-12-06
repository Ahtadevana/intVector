CC = gcc

SRC = main.c intVec.c
TARGET = a

CFLAGS = -Wall -Wextra -Wpedantic -Wshadow \
		 -Werror -Wconversion -Wdouble-promotion \
		 -Wundef
GDBFLAGS = -tui
SANITIZER = -fsanitize=address,undefined

$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) $(SANITIZER) -o $(TARGET)

.PHONY: run test debug clean

run: $(TARGET)
	./$(TARGET)

test:
	$(CC) $(SRC) -o $(TARGET) && ./$(TARGET)

debug:
	$(CC) $(SRC) -o $(TARGET) -g && gdb $(GDBFLAGS) $(TARGET)

clean:
	rm -f $(TARGET)
