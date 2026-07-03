TARGET_DIR = build
SRC_DIR = c

CC = gcc
CFLAGS = -g -Wall -Iheader
SRCS = $(wildcard $(SRC_DIR)/*.c) main.c
OBJS = $(patsubst $(SRC_DIR)/%.c,$(TARGET_DIR)/%.o,$(filter $(SRC_DIR)/%.c,$(SRCS))) \
       $(TARGET_DIR)/main.o
TARGET = main

all: $(TARGET_DIR)/$(TARGET)

$(TARGET_DIR)/$(TARGET): $(OBJS)
	@echo "Linking object files..."
	$(CC) $(LDFLAGS) $^ -o $@
	@echo "Build complete. Executable: $@"

$(TARGET_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET_DIR)/main.o: main.c
	@mkdir -p $(TARGET_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build
	rm -f $(TARGET)