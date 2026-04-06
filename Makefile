# Makefile for Cat Clicker Game
# Compile with SDL2 library

CC = gcc
CFLAGS = -Wall -Wextra -O2 `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs`
EXECUTABLE = cat_clicker

# Source files
SOURCES = cat_clicker.c
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(EXECUTABLE)

# Build executable
$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build complete! Run with: ./$(EXECUTABLE)"

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(EXECUTABLE)
	@echo "Clean complete!"

# Rebuild everything
rebuild: clean all

# Run the game
run: $(EXECUTABLE)
	./$(EXECUTABLE)

.PHONY: all clean rebuild run
