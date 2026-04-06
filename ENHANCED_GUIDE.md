# Cat Clicker Enhanced - Compilation Guide

This version includes proper text rendering using SDL_ttf (TrueType Font support).

## Basic Version vs Enhanced Version

| Feature | Basic | Enhanced |
|---------|-------|----------|
| **Text Rendering** | Rectangle placeholders | Proper fonts with SDL_ttf |
| **Score Display** | Simple indicator | Formatted text |
| **Lives Display** | Simple indicator | Formatted text |
| **Game Over Screen** | Box with indicator | Full text display |
| **Dependencies** | SDL2 only | SDL2 + SDL2_ttf |
| **Compile Complexity** | Simple | Slightly more complex |

**Recommendation:** Use the enhanced version if you want proper text rendering.

## Installation

### Linux (Ubuntu/Debian)

```bash
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install SDL2-devel SDL2_ttf-devel
```

### macOS

```bash
brew install sdl2 sdl2_ttf
```

### Windows (MSYS2)

```bash
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf
```

### Windows (Manual - Download SDL2_ttf)

1. Download SDL2_ttf from https://www.libsdl.org/projects/SDL_ttf/
2. Extract to a location, e.g., `C:\SDL2_ttf`
3. Compile with include and library paths pointing to SDL2_ttf

## Compilation Commands

### Linux/macOS (Recommended)

```bash
gcc -Wall -Wextra -O2 cat_clicker_enhanced.c -o cat_clicker_enhanced \
    `sdl2-config --cflags --libs` -lSDL2_ttf
```

### Windows (MinGW with MSYS2)

```bash
gcc -Wall -Wextra -O2 cat_clicker_enhanced.c -o cat_clicker_enhanced.exe \
    `pkg-config --cflags --libs SDL2 SDL2_ttf`
```

### Windows (Manual paths)

```cmd
gcc -Wall -Wextra -O2 cat_clicker_enhanced.c -o cat_clicker_enhanced.exe \
    -LC:\SDL2\lib -IC:\SDL2\include \
    -LC:\SDL2_ttf\lib -IC:\SDL2_ttf\include \
    -lSDL2 -lSDL2main -lSDL2_ttf
```

## Font Files

The enhanced version will look for fonts at:
- **Linux**: `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`
- **Windows**: `C:\Windows\Fonts\arial.ttf`

Note: If fonts are not found, the program still runs but displays no text.

To use custom fonts, modify these lines in the code:

```c
font = TTF_OpenFont("/path/to/font.ttf", 18);
gameOverFont = TTF_OpenFont("/path/to/bold_font.ttf", 48);
```

## Example Font Paths

### Linux
- `/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf`
- `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`
- `/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf`

### macOS
- `/Library/Fonts/Arial.ttf`
- `/System/Library/Fonts/Helvetica.ttc`

### Windows
- `C:\Windows\Fonts\arial.ttf`
- `C:\Windows\Fonts\times.ttf`
- `C:\Windows\Fonts\verdana.ttf`

## Using a Makefile

Create `Makefile_enhanced`:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -O2 `sdl2-config --cflags` `pkg-config --cflags SDL2_ttf`
LDFLAGS = `sdl2-config --libs` -lSDL2_ttf
EXECUTABLE = cat_clicker_enhanced

all: $(EXECUTABLE)

$(EXECUTABLE): cat_clicker_enhanced.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build complete!"

clean:
	rm -f $(EXECUTABLE)

run: $(EXECUTABLE)
	./$(EXECUTABLE)

.PHONY: all clean run
```

Run with: `make -f Makefile_enhanced`

## Troubleshooting

### Error: SDL_ttf.h not found
- Install libsdl2-ttf-dev (or equivalent for your OS)
- Verify paths with pkg-config:
```bash
pkg-config --cflags SDL2_ttf  # Shows include paths
pkg-config --libs SDL2_ttf     # Shows library paths
```

### Fonts not rendering
- The program doesn't crash if fonts are missing
- Check that font paths exist on your system
- Try alternative fonts from the suggestions above

### Undefined reference to TTF_ functions
- Make sure `-lSDL2_ttf` is in your compile command
- Verify SDL2_ttf library is installed
- On Windows, ensure SDL2_ttf.dll is in your PATH

## Running the Enhanced Version

```bash
./cat_clicker_enhanced  # Linux/macOS
cat_clicker_enhanced.exe  # Windows
```

You should see:
- Properly formatted score and lives display
- Spawn rate indicator
- Full Game Over screen with final score

## Differences in Code

### Text Rendering Function

```c
void drawText(const char *text, int x, int y, SDL_Color color, TTF_Font *font)
```

This function:
1. Renders text to an SDL_Surface using the font
2. Converts surface to texture
3. Copies texture to renderer
4. Cleans up memory

### Game Over Display

In the enhanced version, the game over screen shows:
- "GAME OVER" in large red text
- "Final Score: XXX" in white text
- "Click to restart or press R" instructions

### Font Fallback

If the primary font fails to load, the code gracefully handles it:
- Falls back to the smaller font
- Still renders the game (without text)
- No crashes or errors

## Customization

### Change Default Font
```c
font = TTF_OpenFont("/path/to/your/font.ttf", 18);
```

### Change Font Sizes
First parameter is point size:
```c
font = TTF_OpenFont("font.ttf", 24);  // Larger
font = TTF_OpenFont("font.ttf", 14);  // Smaller
```

### Change Text Colors
Modify SDL_Color when drawing:
```c
drawText(text, x, y, (SDL_Color){255, 255, 0, 255}, font);  // Yellow
drawText(text, x, y, (SDL_Color){0, 255, 0, 255}, font);    // Green
```

## Performance Notes

- Text rendering has minimal performance impact
- Fonts are loaded once at initialization
- Text is rendered to texture each frame (negligible overhead)
- FPS should remain stable at 60+ with text

## Next Steps

To enhance further, consider:
1. **Add Icons/Sprites** - Load actual cat images
2. **Sound Effects** - Integrate SDL_mixer
3. **Configuration File** - Save high scores
4. **Animation** - Animate cat movement and clicks

See the main README.md for more enhancement ideas!
