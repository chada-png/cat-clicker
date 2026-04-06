# Cat Clicker - Quick Reference Guide

## Files in This Project

| File | Purpose |
|------|---------|
| `cat_clicker.c` | Basic version - SDL2 only, works everywhere |
| `cat_clicker_enhanced.c` | Enhanced version - with proper text rendering (SDL_ttf) |
| `Makefile` | Build automation for Linux/macOS |
| `README.md` | Complete documentation and features |
| `WINDOWS_BUILD.md` | Windows-specific compilation guide |
| `ENHANCED_GUIDE.md` | Guide for SDL_ttf enhanced version |
| `QUICK_REFERENCE.md` | This file - quick lookup |

## One-Line Compilation

### Linux/macOS (Basic)
```bash
gcc cat_clicker.c -o cat_clicker `sdl2-config --cflags --libs`
```

### Linux/macOS (Enhanced)
```bash
gcc cat_clicker_enhanced.c -o cat_clicker_enhanced `sdl2-config --cflags --libs` -lSDL2_ttf
```

### Windows (MinGW)
```cmd
gcc cat_clicker.c -o cat_clicker.exe -lSDL2 -lSDL2main
```

### Windows (Visual Studio Code)
Press Ctrl+Shift+B (requires tasks.json setup)

## Game Controls

| Key | Action |
|-----|--------|
| **Left Mouse Click** | Click a cat |
| **R** | Restart game after game over |
| **ESC** | Quit game |

## Game Rules at a Glance

```
START: 3 lives, 0 score
┌─────────────────────────┐
│ COLORFUL CAT (70%) → +10 │  ← Click these!
│ BLACK CAT (30%) → -1 ❤️   │  ← Avoid these!
└─────────────────────────┘
GAME OVER: When lives = 0
DIFFICULTY: Spawn rate increases over time
```

## Code Structure Map

```c
// ════════════════════════════════════════════════════
// CAT CLICKER CODE STRUCTURE
// ════════════════════════════════════════════════════

// 1. DEFINES (top of file)
#define WINDOW_WIDTH 800
#define MAX_CATS 20
// ... other constants

// 2. STRUCTS
typedef struct {
    int x, y, width, height;
    int type;  // 0 = colorful, 1 = black
    int active;
} Cat;

// 3. FUNCTIONS
int init()                           // Setup
void handleEvents()                 // Input
void updateGame()                   // Game logic
void render()                       // Draw
void spawnCat()                     // Create cat

// 4. MAIN LOOP
while (running) {
    handleEvents();
    updateGame();
    render();
}
```

## Key Game Variables

```c
gameState.score       // Current score
gameState.lives       // Remaining lives (start: 3)
gameState.gameOver    // 1 if game ended, 0 otherwise
gameState.spawnRate   // Frames between cat spawns (decreases = faster)
gameState.gameTime    // Total frames elapsed
gameState.cats[MAX_CATS]  // Array of all cats
```

## Important Constants

```c
WINDOW_WIDTH = 800        // Game window width
WINDOW_HEIGHT = 600       // Game window height
MAX_CATS = 20             // Maximum simultaneous cats
INITIAL_SPAWN_RATE = 80   // Frames between spawns (start)
MIN_SPAWN_RATE = 20       // Fastest spawn rate (difficulty cap)
```

## How Spawning Works

```c
spawnCounter++;
if (spawnCounter >= spawnRate) {
    spawnCat();  // Create new cat
    spawnCounter = 0;
}

// Difficulty progression:
// spawnRate decreases over time
// → Cats spawn faster as game progresses
// → Minimum spawn rate = MIN_SPAWN_RATE (can't go below 20)
```

## Collision Detection (Click Detection)

```c
int checkClickCollision(int mouseX, int mouseY) {
    // Check all cats
    for each cat {
        if (mouseX >= cat.x && mouseX <= cat.x + cat.width &&
            mouseY >= cat.y && mouseY <= cat.y + cat.height) {
            return catIndex;  // Hit!
        }
    }
    return -1;  // No hit
}
```

## Cat Type Probability

```c
int typeRoll = rand() % 100;

if (typeRoll < 70)  // 0-69
    type = 0;       // COLORFUL (70% chance)
else                // 70-99
    type = 1;       // BLACK (30% chance)
```

## Event Handling Flow

```
SDL_PollEvent()
├─ SDL_QUIT → running = 0
├─ SDL_MOUSEBUTTONDOWN
│  └─ Check click collision
│     ├─ Colorful cat → score += 10
│     └─ Black cat → lives -= 1
└─ SDL_KEYDOWN
   ├─ ESC → running = 0
   └─ R → restart game
```

## Rendering Pipeline

```c
// Each frame:
1. Clear screen (white background)
2. Draw all active cats (with borders)
3. Draw UI panel (gray rectangle at top)
4. Draw stats (score, lives)
5. If game over → draw overlay and game over screen
6. Present to display
```

## Memory Management

```c
init() {
    SDL_Init()              // Initialize SDL
    SDL_CreateWindow()      // Create window
    SDL_CreateRenderer()    // Create renderer
    TTF_OpenFont()          // Load fonts (enhanced version)
}

cleanup() {
    TTF_CloseFont()         // Free fonts
    SDL_DestroyRenderer()   // Destroy renderer
    SDL_DestroyWindow()     // Destroy window
    SDL_Quit()              // Cleanup SDL
}
```

## Color Values (RGB)

```c
// Common colors
(255, 255, 255)  // White
(0, 0, 0)        // Black
(255, 0, 0)      // Red
(0, 255, 0)      // Green
(0, 0, 255)      // Blue
(255, 255, 0)    // Yellow
(255, 0, 255)    // Magenta
(0, 255, 255)    // Cyan

// Colorful cats = random bright colors:
(100-255, 100-255, 100-255)  // Random RGB in bright range
```

## Game States

```
PLAYING
├─ spawn cats
├─ handle clicks
├─ check collisions
└─ increase difficulty

GAME OVER
├─ stop spawning
├─ show overlay
├─ display final score
└─ wait for restart
```

## Common Modifications

### Change Game Window Size
```c
#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768
```

### Increase Starting Lives
```c
gameState.lives = 5;  // Changed from 3
```

### Adjust Cat Size
```c
cat->width = 80;   // From 50
cat->height = 80;
```

### Change Point Values
```c
gameState.score += 20;  // From 10 for colorful
gameState.lives -= 2;   // From 1 for black
```

### Adjust Spawn Rate
```c
#define INITIAL_SPAWN_RATE 50  // Slower spawn (from 80)
#define MIN_SPAWN_RATE 10      // Faster minimum (from 20)
```

### Change Cat Probability
```c
cat->type = (typeRoll < 80) ? 0 : 1;  // 80% colorful, 20% black
```

## Compilation Checklist

- [ ] SDL2 installed (`sdl2-config` available)
- [ ] SDL2_ttf installed (for enhanced version)
- [ ] GCC or Clang compiler available
- [ ] Can run `gcc --version` in terminal
- [ ] Can find SDL2 headers (`pkg-config --cflags SDL2`)

## Debugging Tips

### Check SDL initialization
```c
printf("SDL Error: %s\n", SDL_GetError());
printf("Font Error: %s\n", TTF_GetError());
```

### Monitor game stats
- Console output every second shows:
  - FPS (frames per second)
  - Current score
  - Remaining lives
  - Active cats on screen
  - Current spawn rate

### Common Issues
- **Black window:** Initialization failed - check console output
- **No cats spawn:** Check spawn rate value and logic
- **Crashes on click:** Collision detection may be wrong
- **Text not showing:** Font file not found (try different paths)

## Performance Tips

- Game runs at 60 FPS (vsync enabled)
- ~5KB memory for game state
- Can handle 20 cats comfortably
- Text rendering (SDL_ttf) is optimized

## Resources

- [SDL2 Documentation](https://wiki.libsdl.org)
- [SDL2_ttf Documentation](https://www.libsdl.org/projects/SDL_ttf/docs/)
- [SDL2 Tutorial](https://lazyfoo.net/tutorials/SDL/)

## Next Steps

1. **Get it running** - Compile and play the game
2. **Experiment** - Try changing constants and see effects
3. **Enhance** - Add new features (sound, animations, etc.)
4. **Polish** - Add high score saving, better graphics
5. **Share** - Show your game to others!

---

**Have fun developing! 🐱🎮**
