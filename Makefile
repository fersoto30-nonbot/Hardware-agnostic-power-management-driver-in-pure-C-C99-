CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude -O2
TARGET = power_sim

# Rutas de origen
SRC_DIR = src
INC_DIR = include

SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/power_manager.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

.PHONY: all clean