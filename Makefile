CC = gcc

SRC = main.c intVec.c
TARGET = a

CFLAGS = -Wall -Wextra -Wpedantic -Wshadow \
		 -Werror -Wconversion -Wdouble-promotion \
		 -Wundef
SANITIZER = -fsanitize= address, undefined

$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) $(SANITIZER) -o $(TARGET)

.PHONY: run clean test

run: $(TARGET)
	./$(TARGET)

test:
	$(CC) $(SRC) -o $(TARGET) && ./$(TARGET)

clean:
	rm -f $(TARGET)
