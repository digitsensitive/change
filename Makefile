CC 		:= gcc
CFLAGS 		:= -Wall -Wextra -Iinclude -Ivendor/raylib/include

RAYLIB_INC 	:= vendor/raylib/include
RAYLIB_LIB 	:= vendor/raylib/lib/libraylib.a
LDFLAGS 	:= -lEGL -lGLESv2 -lgbm -ldrm -lrt -lm -lpthread -ldl -levdev

SRC_DIR 	:= src
INC_DIR 	:= include
BUILD_DIR	:= build
TITLE 		:= change
TARGET 		:= $(BUILD_DIR)/${TITLE}

SRCS 		:= $(wildcard $(SRC_DIR)/*.c)
OBJS 		:= $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

# Link executable
$(TARGET): $(OBJS) $(RAYLIB_LIB)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJS) $(RAYLIB_LIB) -o $@ $(LDFLAGS)

# Compile .c -> .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Format with clang
format:
	@echo "Formatting source and header files ..."
	@find $(SRC_DIR) -type f -name "*.c" -exec clang-format -i {} \;
	@find $(INC_DIR) -type f -name "*.h" -exec clang-format -i {} \;
	@echo "Formatting complete!"

# Cleanup
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
