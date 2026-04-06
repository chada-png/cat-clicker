# Cat Clicker - A 2D Game in C with SDL2

A simple but complete 2D game implemented in pure C using the SDL2 library. Click colorful cats to gain points while avoiding black cats!

## Game Overview

**Objective:** Click colorful cats to earn points without losing all 3 lives to black cats.

### Features

✅ **Window Setup**
- 800x600 SDL2 window
- Smooth rendering with 60 FPS (vsync enabled)
- Event handling for mouse and keyboard input

✅ **Game Objects**
- Cats with position (x, y), dimensions (width, height)
- Two cat types: colorful (70%) and black (30%)
- Up to 20 cats simultaneously on screen

✅ **Spawn System**
- Cats spawn at random positions
- Random type assignment (70% colorful, 30% black)
- Spawn rate controlled by timer
- **Difficulty Feature:** Spawn rate increases over time

✅ **Player Input**
- Mouse click detection with collision checking
- **Colorful Cat:** +10 points
- **Black Cat:** -1 life
- Cat deactivation after successful click

✅ **Game Rules**
- Start with 3 lives
- Score tracking
- Game Over when lives reach 0
- Restart option (click or press R)

✅ **Rendering**
- Simple colored rectangles for cats
- Color variation for visual appeal
- UI panel with game stats (score, lives)
- Game Over overlay screen

✅ **Structure**
- Well-organized functions for each game system
- Clean game loop with separation of concerns
- Proper memory management and cleanup

✅ **Bonus Features**
- Increasing difficulty (spawn rate speeds up)
- FPS counter in console
- Real-time game state info display
- ESC key to quit

## Requirements

### Dependencies
- **SDL2 Library** - For graphics and events
- **GCC/Clang** - C compiler
- **Make** - Build system (optional, but recommended)

### Installation

#### On Ubuntu/Debian:
```bash
sudo apt-get install libsdl2-dev
```

#### On Fedora/RHEL:
```bash
sudo dnf install SDL2-devel
```

#### On macOS:
```bash
brew install sdl2
```

#### On Windows (MinGW):
Download SDL2 development libraries from https://www.libsdl.org/download-2.0.php
Include headers in your compiler path.

## Building

### Option 1: Using Makefile (Recommended)
```bash
cd jeu
make                 # Compile
make run            # Run the game
make clean          # Remove build artifacts
make rebuild        # Clean and rebuild
```

### Option 2: Direct Compilation (Linux/macOS)
```bash
gcc -Wall -Wextra -O2 cat_clicker.c -o cat_clicker `sdl2-config --cflags --libs`
```

### Option 3: Windows with SDL2
```bash
gcc -Wall -Wextra -O2 cat_clicker.c -o cat_clicker -lSDL2 -lSDL2main
```

## Running the Game

```bash
./cat_clicker
```

The game window will open. Use your mouse to click cats!

## Game Controls

| Input | Action |
|-------|--------|
| **Left Click** | Click a cat |
| **R** | Restart after Game Over |
| **ESC** | Quit game |

## Game Mechanics

### Scoring
- **Colorful Cat** 🐱 → +10 points
- **Black Cat** 🖤 → -1 life

### Difficulty Progression
- Spawn rate increases gradually over game time
- Every 5 seconds (300 frames), cats spawn faster
- Minimum spawn rate prevents it from being impossible

### Game State
- **Lives:** Start with 3, lose 1 per black cat
- **Game Over:** When lives = 0
- **Restart:** Click anywhere after game over

## Code Structure

### Main Sections

1. **Constants & Defines** - Game parameters (window size, max cats, spawn rates)
2. **Structures** - `Cat` struct and `GameState` struct
3. **Global Variables** - SDL objects and game state
4. **Initialization (`init()`)** - SDL setup, window/renderer creation
5. **Event Handling (`handleEvents()`)** - Mouse/keyboard input
6. **Game Logic**
   - `updateGame()` - Spawn control, difficulty increase
   - `spawnCat()` - Spawn new cat with random properties
   - `checkClickCollision()` - Detect cat clicks
7. **Rendering (`render()`)** - Draw all game elements
8. **Cleanup (`cleanup()`)** - Proper resource deallocation
9. **Main Loop** - Core game loop with frame timing

###Key Functions

```c
int init();                               // Initialize SDL and game state
void handleEvents(int *running);          // Process input
void updateGame();                        // Update game logic
void render();                            // Draw everything
void spawnCat();                          // Create new cat
int checkClickCollision(int x, int y);   // Check if click hits cat
void cleanup();                           // Free resources
void resetGame();                         // Reset for replay
```

## Future Enhancements

### Easy Improvements
1. **Sound Effects** - Use SDL_mixer
   - Click sound for successful catch
   - Penalty sound for black cats
   - Background music

2. **Better Text Rendering** - Integrate SDL_ttf
   - Proper font rendering for score/lives
   - Instructions on screen
   - Game Over message with score

3. **Visual Effects**
   - Cat animations/sprites
   - Particle effects on click
   - Score pop-up animations

4. **Game Features**
   - High score persistence (file I/O)
   - Pause functionality
   - Different difficulty levels
   - Power-ups (shield, double points)

5. **Cat Movement**
   - Make cats move/bounce around
   - Varying speeds based on type
   - Easing animations

### Advanced Features
- **Graphics** - Load PNG/BMP cat sprites
- **Levels** - Different game modes
- **Leaderboard** - Track best scores
- **Configuration** - Settings file for game parameters

## Code Comments

The source code includes detailed comments explaining:
- Purpose of each function
- Struct field meanings
- Complex logic sections
- Important game mechanics

## Performance Notes

- 60 FPS cap using SDL_RENDERER_PRESENTVSYNC
- Efficient array-based cat storage
- O(n) collision detection (n ≤ 20 cats)
- Minimal memory usage (~5KB game state)

## Troubleshooting

### Compilation Errors
- **"SDL.h not found"** → Install SDL2 development libraries
- **Undefined reference to SDL functions** → Ensure `-lSDL2` is linked
- **Windows DLL missing** → Add SDL2.dll to executable directory

### Runtime Issues
- **Black window** → Check if SDL renderer is initialized
- **No cats appearing** → Verify random position generation
- **Input not working** → Check event handling code

## License

This code is provided as-is for educational purposes.

## About

Created as a complete example of a 2D game in C using SDL2 with:
- Proper project structure
- Clean code organization
- Full feature implementation
- Professional practices (memory management, error handling)

Enjoy Cat Clicker! 🐱
