CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2
TARGET = elasta
SRC = main.c elasta.c
LIBSRC = elasta.c
TEST_SRC = test_elasta.c
TEST_TARGET = test_runner

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SRC) elasta.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

$(TEST_TARGET): $(TEST_SRC) $(LIBSRC) elasta.h greatest.h
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(TEST_SRC) $(LIBSRC)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) *.o
