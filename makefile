CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -I./simplexPackage
LDFLAGS :=

TARGET  := simplex
BUILD   := build

SRCS := main.c simplexPackage/simplex.c
OBJS := $(SRCS:%.c=$(BUILD)/%.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET)

run: $(TARGET)
	./$(TARGET) $(FILE)
