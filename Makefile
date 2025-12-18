CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -DNEBULA_DEBUG -DNEBULA_DLL_EXPORT
LDFLAGS = -lkernel32

SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = tests
BIN_DIR = bin

DLL_NAME = $(BIN_DIR)/nebula_alloc.dll

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

.PHONY: all clean test bench dll

all: $(BIN_DIR)/test_basic $(BIN_DIR)/compare_std $(BIN_DIR)/fragmentation dll

$(BIN_DIR)/test_basic: $(OBJECTS) $(OBJ_DIR)/test_basic.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/compare_std: $(OBJECTS) $(OBJ_DIR)/compare_std.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/fragmentation: $(OBJECTS) $(OBJ_DIR)/fragmentation.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

dll: $(OBJECTS) | $(BIN_DIR)
	$(CC) -shared $(OBJECTS) -o $(DLL_NAME) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/test_basic.o: $(TEST_DIR)/test_basic.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/compare_std.o: benchmarks/compare_std.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/fragmentation.o: benchmarks/fragmentation.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

$(BIN_DIR):
	mkdir $(BIN_DIR)

test: all
	./bin/test_basic

bench: all
	./bin/compare_std
	./bin/fragmentation

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
