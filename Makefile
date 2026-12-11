CC = gcc

CFLAGS = -O3 -march=native -Wall -Wextra
DEBUGFLAGS = -g -O0 -Wall -Wextra -Wshadow -fsanitize=address,undefined
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

GAME_DIR = Flappy Bird
NEURAL_DIR = Neural

SRC = "$(GAME_DIR)"/src/*.c $(NEURAL_DIR)/*.c
TARGET = "$(GAME_DIR)/main"
DEBUG_TARGET = "$(GAME_DIR)/main_debug"

.PHONY: all run debug clean rebuild

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

run: all
	./$(TARGET)

debug:
	$(CC) $(DEBUGFLAGS) $(SRC) -o $(DEBUG_TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET) $(DEBUG_TARGET)

rebuild: clean
	$(MAKE) all