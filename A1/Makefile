CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

TARGET = a1
SRC = a1.c

TEST_INPUT = testcase_0.txt
EXPECTED_OUTPUT = output_0.txt
ACTUAL_OUTPUT = actual_output.txt

.PHONY: all clean test diff

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

test: $(TARGET)
	./$(TARGET) < $(TEST_INPUT) > $(ACTUAL_OUTPUT)

diff: test
	@diff -u $(EXPECTED_OUTPUT) $(ACTUAL_OUTPUT) || echo "❌ Test failed: Output differs."

clean:
	rm -f $(TARGET) $(ACTUAL_OUTPUT)
