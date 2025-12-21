CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -I./src
LDFLAGS :=

TARGET  := simplex
BUILD   := build

SRCS := main.c src/simplex.c
OBJS := $(SRCS:%.c=$(BUILD)/%.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Create build directories as needed, then compile
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET)

# Example: make run FILE=exemple.txt
run: $(TARGET)
	./$(TARGET) $(FILE)
