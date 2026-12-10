CC = gcc

SRC = main.c intVec.c
TARGET = a

CFLAGS = -Wall -Wextra -Wpedantic -Wshadow \
		 -Werror -Wconversion -Wdouble-promotion \
		 -Wundef -fsanitize=address,undefined

$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) $(SANITIZER) -o $(TARGET)

.PHONY: run test debug clean

run: $(TARGET)
	./$(TARGET)

test:
	$(CC) $(SRC) -o $(TARGET) $(CFLAGS) && ./$(TARGET)

debug:
	$(CC) $(SRC) -o $(TARGET) $(CFLAGS) -g && gdb $(TARGET)

clean:
	rm -f $(TARGET)
