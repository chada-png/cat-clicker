#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ============================================================================
// CONSTANTS & DEFINES
// ============================================================================
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define MAX_CATS 20
#define INITIAL_SPAWN_RATE 80  // frames between spawns
#define MIN_SPAWN_RATE 20      // minimum spawn rate (difficulty increase)

// ============================================================================
// STRUCTURES
// ============================================================================

/**
 * Cat structure
 * Represents a single cat in the game
 */
typedef struct {
    int x, y;           // Position
    int width, height;  // Size
    int type;           // 0 = colorful, 1 = black
    int active;         // 1 if visible, 0 if clicked
    SDL_Color color;    // Color for rendering
} Cat;

/**
 * Game state structure
 * Tracks all game variables
 */
typedef struct {
    int score;
    int lives;
    int gameOver;
    int paused;
    int spawnCounter;
    int spawnRate;      // How often to spawn (in frames)
    int gameTime;       // Frame counter (for difficulty)
    Cat cats[MAX_CATS];
    int activeCats;     // Number of active cats
} GameState;

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
GameState gameState;

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================
int init();
void cleanup();
void handleEvents(int *running);
void updateGame();
void render();
void spawnCat();
int checkClickCollision(int mouseX, int mouseY);
void drawFilledRect(int x, int y, int w, int h, SDL_Color color);
void drawText(const char *text, int x, int y, SDL_Color color);
void resetGame();

// ============================================================================
// INITIALIZATION
// ============================================================================

/**
 * Initialize SDL2, window, and renderer
 * Returns 1 on success, 0 on failure
 */
int init() {
    srand(time(NULL));
    
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }
    
    // Create window
    window = SDL_CreateWindow(
        "Cat Clicker",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }
    
    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }
    
    // Initialize game state
    gameState.score = 0;
    gameState.lives = 3;
    gameState.gameOver = 0;
    gameState.paused = 0;
    gameState.spawnCounter = 0;
    gameState.spawnRate = INITIAL_SPAWN_RATE;
    gameState.gameTime = 0;
    gameState.activeCats = 0;
    memset(gameState.cats, 0, sizeof(gameState.cats));
    
    return 1;
}

/**
 * Cleanup and free resources
 */
void cleanup() {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = NULL;
    }
    SDL_Quit();
}

// ============================================================================
// GAME LOGIC
// ============================================================================

/**
 * Spawn a new cat at random position
 * Type is random: 70% colorful, 30% black
 */
void spawnCat() {
    // Find first inactive cat slot
    for (int i = 0; i < MAX_CATS; i++) {
        if (!gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            
            // Random position
            cat->x = rand() % (WINDOW_WIDTH - 50);
            cat->y = rand() % (WINDOW_HEIGHT - 100) + 50;  // Leave space for UI
            cat->width = 50;
            cat->height = 50;
            
            // Random type with 70% colorful, 30% black
            int typeRoll = rand() % 100;
            cat->type = (typeRoll < 70) ? 0 : 1;
            cat->active = 1;
            
            // Assign color
            if (cat->type == 0) {
                // Colorful cat - random bright color
                cat->color.r = (rand() % 150) + 100;
                cat->color.g = (rand() % 150) + 100;
                cat->color.b = (rand() % 150) + 100;
                cat->color.a = 255;
            } else {
                // Black cat
                cat->color.r = 0;
                cat->color.g = 0;
                cat->color.b = 0;
                cat->color.a = 255;
            }
            
            gameState.activeCats++;
            break;
        }
    }
}

/**
 * Check if a click at (mouseX, mouseY) hits a cat
 * Returns cat index if hit, -1 if no hit
 */
int checkClickCollision(int mouseX, int mouseY) {
    for (int i = 0; i < MAX_CATS; i++) {
        if (gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            
            // Check if click is inside cat rectangle
            if (mouseX >= cat->x && mouseX <= cat->x + cat->width &&
                mouseY >= cat->y && mouseY <= cat->y + cat->height) {
                return i;
            }
        }
    }
    return -1;
}

/**
 * Handle events (input, window close, etc.)
 */
void handleEvents(int *running) {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                *running = 0;
                break;
                
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT && !gameState.gameOver) {
                    int mouseX = event.button.x;
                    int mouseY = event.button.y;
                    
                    int catHit = checkClickCollision(mouseX, mouseY);
                    if (catHit != -1) {
                        Cat *cat = &gameState.cats[catHit];
                        
                        if (cat->type == 0) {
                            // Colorful cat - gain points
                            gameState.score += 10;
                        } else {
                            // Black cat - lose lives
                            gameState.lives--;
                            if (gameState.lives <= 0) {
                                gameState.gameOver = 1;
                            }
                        }
                        
                        // Deactivate cat
                        cat->active = 0;
                        gameState.activeCats--;
                    }
                } else if (gameState.gameOver) {
                    // Player clicked during game over - restart
                    resetGame();
                }
                break;
                
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    *running = 0;
                }
                if (event.key.keysym.sym == SDLK_r && gameState.gameOver) {
                    resetGame();
                }
                break;
        }
    }
}

/**
 * Update game logic
 */
void updateGame() {
    if (gameState.gameOver) {
        return;  // Don't update if game is over
    }
    
    gameState.gameTime++;
    gameState.spawnCounter++;
    
    // Update spawn rate based on game progress (difficulty increase)
    // Every 300 frames, decrease spawn rate (spawn faster)
    if (gameState.spawnRate > MIN_SPAWN_RATE) {
        gameState.spawnRate = INITIAL_SPAWN_RATE - (gameState.gameTime / 300);
        if (gameState.spawnRate < MIN_SPAWN_RATE) {
            gameState.spawnRate = MIN_SPAWN_RATE;
        }
    }
    
    // Spawn cats based on spawn rate timer
    if (gameState.spawnCounter >= gameState.spawnRate) {
        if (gameState.activeCats < MAX_CATS) {
            spawnCat();
        }
        gameState.spawnCounter = 0;
    }
}

/**
 * Draw a filled rectangle with given color
 */
void drawFilledRect(int x, int y, int w, int h, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(renderer, &rect);
}

/**
 * Simple text drawing (without SDL_ttf)
 * This is a placeholder - for better text, use SDL_ttf
 */
void drawText(const char *text, int x, int y, SDL_Color color) {
    // Simple approach: We'll draw the text coordinate as placeholder
    // For production use, implement with SDL_ttf
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    // Note: Proper text rendering requires SDL_ttf
    // This is just a placeholder to indicate text position
}

/**
 * Render the entire game
 */
void render() {
    // Clear screen with white background
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    // Draw all active cats
    for (int i = 0; i < MAX_CATS; i++) {
        if (gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            drawFilledRect(cat->x, cat->y, cat->width, cat->height, cat->color);
            
            // Draw border around cat
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
            SDL_Rect catRect = {cat->x, cat->y, cat->width, cat->height};
            SDL_RenderDrawRect(renderer, &catRect);
        }
    }
    
    // Draw UI panel at top
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_Rect uiPanel = {0, 0, WINDOW_WIDTH, 40};
    SDL_RenderFillRect(renderer, &uiPanel);
    
    // Draw UI text (using simple rectangles as placeholder)
    // Score display
    drawFilledRect(10, 10, 30, 20, (SDL_Color){0, 0, 0, 255});
    
    // Lives display
    drawFilledRect(WINDOW_WIDTH - 80, 10, 70, 20, (SDL_Color){0, 0, 0, 255});
    
    // Draw game over screen if needed
    if (gameState.gameOver) {
        // Semi-transparent overlay
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_Rect overlay = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
        SDL_RenderFillRect(renderer, &overlay);
        
        // Game Over box
        drawFilledRect(WINDOW_WIDTH/2 - 150, WINDOW_HEIGHT/2 - 100, 300, 200, 
                      (SDL_Color){50, 50, 50, 255});
        
        // Draw "GAME OVER" indicator (using rectangles)
        drawFilledRect(WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 60, 200, 30,
                      (SDL_Color){255, 0, 0, 255});
    }
    
    // Present renderer
    SDL_RenderPresent(renderer);
}

/**
 * Reset game state for restart
 */
void resetGame() {
    gameState.score = 0;
    gameState.lives = 3;
    gameState.gameOver = 0;
    gameState.spawnCounter = 0;
    gameState.spawnRate = INITIAL_SPAWN_RATE;
    gameState.gameTime = 0;
    gameState.activeCats = 0;
    memset(gameState.cats, 0, sizeof(gameState.cats));
}

// ============================================================================
// MAIN GAME LOOP
// ============================================================================

int main(int argc, char *argv[]) {
    // Initialize game
    if (!init()) {
        printf("Failed to initialize game!\n");
        return 1;
    }
    
    printf("=== CAT CLICKER ===\n");
    printf("Click colorful cats to gain points!\n");
    printf("Avoid black cats or lose lives!\n");
    printf("You start with 3 lives.\n");
    printf("Difficulty increases over time.\n");
    printf("ESC to quit, R to restart after game over.\n\n");
    
    int running = 1;
    int frameCount = 0;
    Uint32 frameTime = SDL_GetTicks();
    
    // Main game loop
    while (running) {
        // Handle input
        handleEvents(&running);
        
        // Update game logic
        updateGame();
        
        // Render graphics
        render();
        
        // Frame timing
        frameCount++;
        Uint32 currentTime = SDL_GetTicks();
        if (currentTime - frameTime >= 1000) {
            // Print stats every second
            printf("FPS: %d | Score: %d | Lives: %d | Active Cats: %d | Spawn Rate: %d\n",
                   frameCount, gameState.score, gameState.lives, 
                   gameState.activeCats, gameState.spawnRate);
            frameCount = 0;
            frameTime = currentTime;
        }
    }
    
    // Cleanup
    cleanup();
    printf("\nThanks for playing Cat Clicker!\n");
    
    return 0;
}
