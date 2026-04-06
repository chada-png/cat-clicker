#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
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
#define INITIAL_SPAWN_RATE 80
#define MIN_SPAWN_RATE 20

// ============================================================================
// STRUCTURES
// ============================================================================

typedef struct {
    int x, y;
    int width, height;
    int type;           // 0 = colorful, 1 = black
    int active;
    SDL_Color color;
} Cat;

typedef struct {
    int score;
    int lives;
    int gameOver;
    int paused;
    int spawnCounter;
    int spawnRate;
    int gameTime;
    Cat cats[MAX_CATS];
    int activeCats;
} GameState;

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
TTF_Font *font = NULL;
TTF_Font *gameOverFont = NULL;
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
void drawText(const char *text, int x, int y, SDL_Color color, TTF_Font *font);
void resetGame();

// ============================================================================
// INITIALIZATION
// ============================================================================

int init() {
    srand(time(NULL));
    
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }
    
    // Initialize SDL_ttf for text
    if (TTF_Init() == -1) {
        printf("SDL_ttf could not initialize! TTF_Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 0;
    }
    
    // Create window
    window = SDL_CreateWindow(
        "Cat Clicker - Enhanced with Text",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 0;
    }
    
    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 0;
    }
    
    // Load fonts
    // Try to load system fonts
    font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 18);
    
    #ifdef _WIN32
    // Windows font paths
    if (!font) {
        font = TTF_OpenFont("C:\\Windows\\Fonts\\arial.ttf", 18);
    }
    #endif
    
    if (!font) {
        printf("Warning: Could not load font! Error: %s\n", TTF_GetError());
        printf("Using SDL_ttf, but font file not found. Continuing...\n");
    }
    
    // Load larger font for game over
    gameOverFont = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 48);
    
    #ifdef _WIN32
    if (!gameOverFont) {
        gameOverFont = TTF_OpenFont("C:\\Windows\\Fonts\\arialbd.ttf", 48);
    }
    #endif
    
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

void cleanup() {
    if (font) {
        TTF_CloseFont(font);
        font = NULL;
    }
    if (gameOverFont) {
        TTF_CloseFont(gameOverFont);
        gameOverFont = NULL;
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = NULL;
    }
    TTF_Quit();
    SDL_Quit();
}

// ============================================================================
// GAME LOGIC
// ============================================================================

void spawnCat() {
    for (int i = 0; i < MAX_CATS; i++) {
        if (!gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            
            cat->x = rand() % (WINDOW_WIDTH - 50);
            cat->y = rand() % (WINDOW_HEIGHT - 150) + 50;
            cat->width = 50;
            cat->height = 50;
            
            int typeRoll = rand() % 100;
            cat->type = (typeRoll < 70) ? 0 : 1;
            cat->active = 1;
            
            if (cat->type == 0) {
                cat->color.r = (rand() % 150) + 100;
                cat->color.g = (rand() % 150) + 100;
                cat->color.b = (rand() % 150) + 100;
                cat->color.a = 255;
            } else {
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

int checkClickCollision(int mouseX, int mouseY) {
    for (int i = 0; i < MAX_CATS; i++) {
        if (gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            
            if (mouseX >= cat->x && mouseX <= cat->x + cat->width &&
                mouseY >= cat->y && mouseY <= cat->y + cat->height) {
                return i;
            }
        }
    }
    return -1;
}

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
                            gameState.score += 10;
                        } else {
                            gameState.lives--;
                            if (gameState.lives <= 0) {
                                gameState.gameOver = 1;
                            }
                        }
                        
                        cat->active = 0;
                        gameState.activeCats--;
                    }
                } else if (gameState.gameOver) {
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

void updateGame() {
    if (gameState.gameOver) {
        return;
    }
    
    gameState.gameTime++;
    gameState.spawnCounter++;
    
    if (gameState.spawnRate > MIN_SPAWN_RATE) {
        gameState.spawnRate = INITIAL_SPAWN_RATE - (gameState.gameTime / 300);
        if (gameState.spawnRate < MIN_SPAWN_RATE) {
            gameState.spawnRate = MIN_SPAWN_RATE;
        }
    }
    
    if (gameState.spawnCounter >= gameState.spawnRate) {
        if (gameState.activeCats < MAX_CATS) {
            spawnCat();
        }
        gameState.spawnCounter = 0;
    }
}

void drawFilledRect(int x, int y, int w, int h, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(renderer, &rect);
}

/**
 * Draw text using SDL_ttf
 * If font is not loaded, this will still work but won't render text
 */
void drawText(const char *text, int x, int y, SDL_Color color, TTF_Font *font) {
    if (!font) {
        return;  // Font not loaded
    }
    
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    if (surface) {
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
        
        SDL_Rect dst;
        dst.x = x;
        dst.y = y;
        dst.w = surface->w;
        dst.h = surface->h;
        
        SDL_RenderCopy(renderer, texture, NULL, &dst);
        
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
}

void render() {
    // Clear screen
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    // Draw cats
    for (int i = 0; i < MAX_CATS; i++) {
        if (gameState.cats[i].active) {
            Cat *cat = &gameState.cats[i];
            drawFilledRect(cat->x, cat->y, cat->width, cat->height, cat->color);
            
            // Border
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
            SDL_Rect catRect = {cat->x, cat->y, cat->width, cat->height};
            SDL_RenderDrawRect(renderer, &catRect);
        }
    }
    
    // Draw UI panel
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_Rect uiPanel = {0, 0, WINDOW_WIDTH, 45};
    SDL_RenderFillRect(renderer, &uiPanel);
    
    // Draw text
    if (font) {
        char scoreText[50];
        sprintf(scoreText, "Score: %d", gameState.score);
        drawText(scoreText, 20, 10, (SDL_Color){0, 0, 0, 255}, font);
        
        char livesText[50];
        sprintf(livesText, "Lives: %d", gameState.lives);
        drawText(livesText, WINDOW_WIDTH - 150, 10, (SDL_Color){0, 0, 0, 255}, font);
        
        char spawnerText[50];
        sprintf(spawnerText, "Spawn Rate: %d", gameState.spawnRate);
        drawText(spawnerText, WINDOW_WIDTH / 2 - 80, 10, (SDL_Color){50, 50, 50, 255}, font);
    }
    
    // Game over screen
    if (gameState.gameOver) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_Rect overlay = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
        SDL_RenderFillRect(renderer, &overlay);
        
        // Game over box
        drawFilledRect(WINDOW_WIDTH/2 - 200, WINDOW_HEIGHT/2 - 120, 400, 240,
                      (SDL_Color){50, 50, 50, 255});
        
        // Game over title
        if (font) {
            drawText("GAME OVER", WINDOW_WIDTH/2 - 120, WINDOW_HEIGHT/2 - 100,
                    (SDL_Color){255, 0, 0, 255}, gameOverFont ? gameOverFont : font);
            
            char finalScore[100];
            sprintf(finalScore, "Final Score: %d", gameState.score);
            drawText(finalScore, WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 20,
                    (SDL_Color){255, 255, 255, 255}, font);
            
            drawText("Click to restart or press R", WINDOW_WIDTH/2 - 120, WINDOW_HEIGHT/2 + 40,
                    (SDL_Color){255, 255, 255, 255}, font);
        }
    }
    
    SDL_RenderPresent(renderer);
}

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
// MAIN
// ============================================================================

int main(int argc, char *argv[]) {
    if (!init()) {
        printf("Failed to initialize game!\n");
        return 1;
    }
    
    printf("=== CAT CLICKER (Enhanced Version with SDL_ttf) ===\n");
    printf("Click colorful cats to gain points!\n");
    printf("Avoid black cats or lose lives!\n");
    printf("You start with 3 lives.\n");
    printf("Difficulty increases over time.\n");
    printf("ESC to quit, R to restart after game over.\n\n");
    
    if (!font) {
        printf("WARNING: Font not loaded. Compile with SDL_ttf support.\n");
        printf("On Linux: sudo apt install libsdl2-ttf-dev\n");
        printf("On macOS: brew install sdl2_ttf\n");
        printf("On Windows: Download SDL2_ttf development libraries\n\n");
    }
    
    int running = 1;
    int frameCount = 0;
    Uint32 frameTime = SDL_GetTicks();
    
    while (running) {
        handleEvents(&running);
        updateGame();
        render();
        
        frameCount++;
        Uint32 currentTime = SDL_GetTicks();
        if (currentTime - frameTime >= 1000) {
            printf("FPS: %d | Score: %d | Lives: %d | Active Cats: %d | Spawn Rate: %d\n",
                   frameCount, gameState.score, gameState.lives,
                   gameState.activeCats, gameState.spawnRate);
            frameCount = 0;
            frameTime = currentTime;
        }
    }
    
    cleanup();
    printf("\nThanks for playing Cat Clicker!\n");
    
    return 0;
}
