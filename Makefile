CC = gcc
CFLAGS = -Wall -std=c11 -I$(SRC_DIR) -MMD -MP

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/$(TEST_DIR)/%.o, $(TEST_SRCS))

DEPS = $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

# everything except main.o, so the test binary can supply its own main()
LIB_OBJS = $(filter-out $(BUILD_DIR)/main.o, $(OBJS))

TARGET = $(BUILD_DIR)/main
TEST_TARGET = $(BUILD_DIR)/runtests

.PHONY: all
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_TARGET): $(LIB_OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TEST_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)/$(TEST_DIR)
	$(CC) $(CFLAGS) -I$(TEST_DIR) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/$(TEST_DIR):
	mkdir -p $(BUILD_DIR)/$(TEST_DIR)

-include $(DEPS)

.PHONY: run
run: $(TARGET)
	./$(TARGET)

.PHONY: test
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# same tests under AddressSanitizer + UBSan.
# separate build dir so sanitized objects never mix with the normal ones
.PHONY: test-asan
test-asan:
	$(MAKE) test BUILD_DIR=$(BUILD_DIR)/asan \
	    CFLAGS="-Wall -std=c11 -I$(SRC_DIR) -MMD -MP -g -fsanitize=address,undefined"

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
