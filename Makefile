CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude

BUILD_DIR = build
SRC_DIR = src

SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/avl.c \
       $(SRC_DIR)/heap.c \
       $(SRC_DIR)/grafo.c \
       $(SRC_DIR)/busqueda.c \
       $(SRC_DIR)/ordenamiento.c \
       $(SRC_DIR)/optimizacion.c \
       $(SRC_DIR)/archivos.c \
       $(SRC_DIR)/interfaz.c

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

ifeq ($(OS),Windows_NT)
    TARGET = $(BUILD_DIR)/decisionlab.exe
    LDFLAGS =
    MKDIR_BUILD = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
    RM_BUILD = if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
    RUN_CMD = $(BUILD_DIR)\decisionlab.exe
else
    TARGET = $(BUILD_DIR)/decisionlab
    LDFLAGS = -lm
    MKDIR_BUILD = mkdir -p $(BUILD_DIR)
    RM_BUILD = rm -rf $(BUILD_DIR)
    RUN_CMD = ./$(TARGET)
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(MKDIR_BUILD)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR_BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	$(RUN_CMD)

clean:
	$(RM_BUILD)

.PHONY: all run clean