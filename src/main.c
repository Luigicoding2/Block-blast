#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

#if defined(_WIN32)
    #pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#endif

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define GRID_SIZE 8
#define CELL_SIZE 40
#define BOARD_X (SCREEN_WIDTH / 2 - (GRID_SIZE * CELL_SIZE) / 2)
#define BOARD_Y 50

#define MAX_PARTICLES 1000

Color N_RED = {255, 89, 94, 255};
Color N_BLUE = {25, 130, 196, 255};
Color N_GREEN = {138, 201, 38, 255};
Color N_YELLOW = {255, 202, 58, 255};
Color N_PURPLE = {106, 76, 147, 255};
Color N_ORANGE = {255, 146, 76, 255};
Color N_MAGENTA = {255, 0, 128, 255};
Color N_CYAN = {0, 255, 255, 255};
Color N_LIME = {192, 255, 0, 255};
Color N_PINK = {255, 105, 180, 255};

typedef struct {
    int grid[5][5];
    int rows, cols;
    Color color;
} ShapeDef;

Color board[GRID_SIZE][GRID_SIZE] = {0};
bool isCellFilled[GRID_SIZE][GRID_SIZE] = {0};

ShapeDef shapePool[10] = {0};

void InitShapes() {
    shapePool[0] = (ShapeDef){ {{1}}, 1, 1, N_RED };
    shapePool[1] = (ShapeDef){ {{1,1},{1,1}}, 2, 2, N_BLUE };
    shapePool[2] = (ShapeDef){ {{1,1,1},{1,1,1},{1,1,1}}, 3, 3, N_GREEN };
    shapePool[3] = (ShapeDef){ {{1},{1},{1}}, 3, 1, N_YELLOW };
    shapePool[4] = (ShapeDef){ {{1,1,1}}, 1, 3, N_PURPLE };
    shapePool[5] = (ShapeDef){ {{1,0},{1,1}}, 2, 2, N_ORANGE };
    shapePool[6] = (ShapeDef){ {{1,0,0},{1,0,0},{1,1,1}}, 3, 3, N_MAGENTA };
    shapePool[7] = (ShapeDef){ {{1},{1},{1},{1}}, 4, 1, N_CYAN };
    shapePool[8] = (ShapeDef){ {{1,1,1,1}}, 1, 4, N_LIME };
    shapePool[9] = (ShapeDef){ {{1,1,1},{0,1,0}}, 2, 3, N_PINK };
}

typedef struct {
    ShapeDef def;
    Vector2 pos;
    Vector2 targetPos; 
    Vector2 startPos;
    bool isDragging;
    bool isPlaced;
    Vector2 dragOffset;
} DraggableShape;

DraggableShape shapes[3];
int score = 0;
bool isGameOver = false;
float shakeIntensity = 0.0f;

Sound sndPlace;
Sound sndClear;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    float life;
    float maxLife;
    Color color;
    bool active;
} Particle;
Particle particles[MAX_PARTICLES] = {0};

void SpawnExplosion(Vector2 pos, Color color) {
    int count = GetRandomValue(15, 25);
    for (int i = 0; i < MAX_PARTICLES && count > 0; i++) {
        if (!particles[i].active) {
            particles[i].active = true;
            particles[i].pos = pos;
            float angle = GetRandomValue(0, 360) * DEG2RAD;
            float speed = GetRandomValue(100, 400);
            particles[i].vel = (Vector2){ cosf(angle)*speed, sinf(angle)*speed };
            particles[i].life = (float)GetRandomValue(50, 150) / 100.0f;
            particles[i].maxLife = particles[i].life;
            particles[i].color = color;
            count--;
        }
    }
}

const char* clearMessages[] = {"SHEESH!", "GAMER MOMENT!", "TOUCHDOWN!", "POGGERS!", "BING CHILLING!"};
const char* currentMessage = "";
float messageTimer = 0.0f;
float messageScale = 1.0f;

void SpawnShapes() {
    Color palette[] = { N_RED, N_BLUE, N_GREEN, N_YELLOW, N_PURPLE, N_ORANGE, N_MAGENTA, N_CYAN, N_LIME, N_PINK };
    for (int i = 0; i < 3; i++) {
        shapes[i].def = shapePool[GetRandomValue(0, 9)];
        shapes[i].def.color = palette[GetRandomValue(0, 9)];
        shapes[i].startPos = (Vector2){ 150 + i * 200, 480 };

        shapes[i].pos = (Vector2){ shapes[i].startPos.x, shapes[i].startPos.y + 200 }; 
        shapes[i].targetPos = shapes[i].startPos;
        shapes[i].isDragging = false;
        shapes[i].isPlaced = false;
    }
}

bool CheckGameOver() {
    for (int i = 0; i < 3; i++) {
        if (shapes[i].isPlaced) continue;
        ShapeDef* s = &shapes[i].def;
        for (int r = 0; r <= GRID_SIZE - s->rows; r++) {
            for (int c = 0; c <= GRID_SIZE - s->cols; c++) {
                bool canFit = true;
                for (int sr = 0; sr < s->rows; sr++) {
                    for (int sc = 0; sc < s->cols; sc++) {
                        if (s->grid[sr][sc] == 1 && isCellFilled[r + sr][c + sc]) {
                            canFit = false; break;
                        }
                    }
                    if (!canFit) break;
                }
                if (canFit) return false;
            }
        }
    }
    return true;
}

void CheckLines() {
    int rowsToClear[GRID_SIZE] = {0};
    int colsToClear[GRID_SIZE] = {0};
    int linesCleared = 0;

    for (int r = 0; r < GRID_SIZE; r++) {
        bool full = true;
        for (int c = 0; c < GRID_SIZE; c++) {
            if (!isCellFilled[r][c]) full = false;
        }
        if (full) { rowsToClear[r] = 1; linesCleared++; }
    }

    for (int c = 0; c < GRID_SIZE; c++) {
        bool full = true;
        for (int r = 0; r < GRID_SIZE; r++) {
            if (!isCellFilled[r][c]) full = false;
        }
        if (full) { colsToClear[c] = 1; linesCleared++; }
    }

    for (int r = 0; r < GRID_SIZE; r++) {
        if (rowsToClear[r]) {
            for (int c = 0; c < GRID_SIZE; c++) {
                if (isCellFilled[r][c]) {
                    SpawnExplosion((Vector2){BOARD_X + c*CELL_SIZE + CELL_SIZE/2, BOARD_Y + r*CELL_SIZE + CELL_SIZE/2}, board[r][c]);
                    isCellFilled[r][c] = false;
                }
            }
        }
    }
    for (int c = 0; c < GRID_SIZE; c++) {
        if (colsToClear[c]) {
            for (int r = 0; r < GRID_SIZE; r++) {
                if (isCellFilled[r][c]) {
                    SpawnExplosion((Vector2){BOARD_X + c*CELL_SIZE + CELL_SIZE/2, BOARD_Y + r*CELL_SIZE + CELL_SIZE/2}, board[r][c]);
                    isCellFilled[r][c] = false;
                }
            }
        }
    }

    if (linesCleared > 0) {
        score += linesCleared * 100;
        currentMessage = clearMessages[GetRandomValue(0, 4)];
        messageTimer = 1.5f;
        messageScale = 2.0f; 
        shakeIntensity = 15.0f * linesCleared; 
        PlaySound(sndClear);
    } else {
        shakeIntensity = 3.0f; 
    }
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Block Blast Replica");
    InitAudioDevice();
    sndPlace = LoadSound("place.wav");
    sndClear = LoadSound("clear.wav");

    SetTargetFPS(60);
    SetRandomSeed(time(NULL));

    InitShapes();
    SpawnShapes();

    int draggingIndex = -1;
    Camera2D camera = { 0 };
    camera.zoom = 1.0f;

    bool dragWindow = false;
    bool forceClose = false;

    while (!WindowShouldClose() && !forceClose) {
        float dt = GetFrameTime();

        if (shakeIntensity > 0) {
            shakeIntensity -= 30.0f * dt;
            if (shakeIntensity < 0) shakeIntensity = 0;
            camera.offset = (Vector2){ (float)GetRandomValue(-100, 100)/100.0f * shakeIntensity, (float)GetRandomValue(-100, 100)/100.0f * shakeIntensity };
        } else {
            camera.offset = (Vector2){ 0, 0 };
        }

        if (messageTimer > 0) {
            messageTimer -= dt;
            messageScale += (1.0f - messageScale) * 10.0f * dt; 
        }

        for (int i = 0; i < MAX_PARTICLES; i++) {
            if (particles[i].active) {
                particles[i].pos.x += particles[i].vel.x * dt;
                particles[i].pos.y += particles[i].vel.y * dt;
                particles[i].vel.y += 800.0f * dt; 
                particles[i].life -= dt;
                if (particles[i].life <= 0) particles[i].active = false;
            }
        }

        if (isGameOver) {
            if (IsKeyPressed(KEY_ENTER)) {
                for (int r = 0; r < GRID_SIZE; r++) {
                    for (int c = 0; c < GRID_SIZE; c++) {
                        isCellFilled[r][c] = false;
                    }
                }
                score = 0;
                isGameOver = false;
                SpawnShapes();
            }
        } else {
            Vector2 mousePos = GetMousePosition();

            Rectangle titleBar = { 0, 0, SCREEN_WIDTH, 40 };
            Rectangle closeBtn = { SCREEN_WIDTH - 40, 0, 40, 40 };

            if (CheckCollisionPointRec(mousePos, closeBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                forceClose = true;
            }

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, titleBar) && !CheckCollisionPointRec(mousePos, closeBtn)) {
                dragWindow = true;
            }
            if (dragWindow) {
                Vector2 delta = GetMouseDelta();
                Vector2 winPos = GetWindowPosition();
                SetWindowPosition(winPos.x + delta.x, winPos.y + delta.y);
                if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) dragWindow = false;
            }

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !CheckCollisionPointRec(mousePos, titleBar)) {
                for (int i = 0; i < 3; i++) {
                    if (shapes[i].isPlaced) continue;
                    Rectangle box = { shapes[i].pos.x, shapes[i].pos.y, shapes[i].def.cols * CELL_SIZE, shapes[i].def.rows * CELL_SIZE };
                    if (CheckCollisionPointRec(mousePos, box)) {
                        draggingIndex = i;
                        shapes[i].isDragging = true;

                        shapes[i].dragOffset = (Vector2){ mousePos.x - shapes[i].pos.x, mousePos.y - shapes[i].pos.y };
                        break;
                    }
                }
            }

            for (int i = 0; i < 3; i++) {
                if (shapes[i].isPlaced) continue;
                if (i == draggingIndex) {

                    shapes[i].pos = (Vector2){ mousePos.x - shapes[i].dragOffset.x, mousePos.y - shapes[i].dragOffset.y };
                } else {

                    shapes[i].pos.x += (shapes[i].targetPos.x - shapes[i].pos.x) * 15.0f * dt;
                    shapes[i].pos.y += (shapes[i].targetPos.y - shapes[i].pos.y) * 15.0f * dt;
                }
            }

            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && draggingIndex != -1) {
                DraggableShape* s = &shapes[draggingIndex];
                s->isDragging = false;

                float snapX = round((s->pos.x - BOARD_X) / CELL_SIZE);
                float snapY = round((s->pos.y - BOARD_Y) / CELL_SIZE);
                int gridC = (int)snapX;
                int gridR = (int)snapY;

                bool canPlace = true;
                if (gridR < 0 || gridC < 0 || gridR + s->def.rows > GRID_SIZE || gridC + s->def.cols > GRID_SIZE) {
                    canPlace = false;
                } else {
                    for (int r = 0; r < s->def.rows; r++) {
                        for (int c = 0; c < s->def.cols; c++) {
                            if (s->def.grid[r][c] == 1 && isCellFilled[gridR + r][gridC + c]) {
                                canPlace = false;
                            }
                        }
                    }
                }

                if (canPlace) {
                    for (int r = 0; r < s->def.rows; r++) {
                        for (int c = 0; c < s->def.cols; c++) {
                            if (s->def.grid[r][c] == 1) {
                                isCellFilled[gridR + r][gridC + c] = true;
                                board[gridR + r][gridC + c] = s->def.color;
                            }
                        }
                    }
                    s->isPlaced = true;
                    score += 10;
                    PlaySound(sndPlace);
                    CheckLines();

                    if (shapes[0].isPlaced && shapes[1].isPlaced && shapes[2].isPlaced) {
                        SpawnShapes();
                    }
                    isGameOver = CheckGameOver();
                } else {
                    s->targetPos = s->startPos; 
                }
                draggingIndex = -1;
            }
        }

        BeginDrawing();
        ClearBackground((Color){ 15, 15, 20, 255 }); 

        BeginMode2D(camera);

        for (int r = 0; r < GRID_SIZE; r++) {
            for (int c = 0; c < GRID_SIZE; c++) {
                Rectangle rect = { BOARD_X + c * CELL_SIZE, BOARD_Y + r * CELL_SIZE, CELL_SIZE - 2, CELL_SIZE - 2 };
                if (isCellFilled[r][c]) {

                    DrawRectangleRounded(rect, 0.2f, 4, board[r][c]);
                    Color bright = board[r][c];
                    bright.r = (bright.r + 255)/2; bright.g = (bright.g + 255)/2; bright.b = (bright.b + 255)/2;
                    DrawRectangleRoundedLines(rect, 0.2f, 4, 2, bright);
                } else {
                    DrawRectangleRounded(rect, 0.2f, 4, (Color){ 30, 30, 40, 255 });
                }
            }
        }

        if (draggingIndex != -1) {
            DraggableShape* s = &shapes[draggingIndex];
            float snapX = round((s->pos.x - BOARD_X) / CELL_SIZE);
            float snapY = round((s->pos.y - BOARD_Y) / CELL_SIZE);
            int gridC = (int)snapX;
            int gridR = (int)snapY;

            bool canPlace = true;
            if (gridR >= 0 && gridC >= 0 && gridR + s->def.rows <= GRID_SIZE && gridC + s->def.cols <= GRID_SIZE) {
                for (int r = 0; r < s->def.rows; r++) {
                    for (int c = 0; c < s->def.cols; c++) {
                        if (s->def.grid[r][c] == 1 && isCellFilled[gridR + r][gridC + c]) {
                            canPlace = false;
                        }
                    }
                }
                if (canPlace) {
                    for (int r = 0; r < s->def.rows; r++) {
                        for (int c = 0; c < s->def.cols; c++) {
                            if (s->def.grid[r][c] == 1) {
                                Rectangle rect = { BOARD_X + (gridC + c) * CELL_SIZE, BOARD_Y + (gridR + r) * CELL_SIZE, CELL_SIZE - 2, CELL_SIZE - 2 };
                                DrawRectangleRounded(rect, 0.2f, 4, Fade(s->def.color, 0.4f)); 
                            }
                        }
                    }
                }
            }
        }

        for (int i = 0; i < 3; i++) {
            if (shapes[i].isPlaced) continue;

            for (int r = 0; r < shapes[i].def.rows; r++) {
                for (int c = 0; c < shapes[i].def.cols; c++) {
                    if (shapes[i].def.grid[r][c] == 1) {
                        Rectangle shadow = { shapes[i].pos.x + c * CELL_SIZE + 4, shapes[i].pos.y + r * CELL_SIZE + 4, CELL_SIZE - 2, CELL_SIZE - 2 };
                        DrawRectangleRounded(shadow, 0.2f, 4, Fade(BLACK, 0.5f));
                    }
                }
            }

            for (int r = 0; r < shapes[i].def.rows; r++) {
                for (int c = 0; c < shapes[i].def.cols; c++) {
                    if (shapes[i].def.grid[r][c] == 1) {
                        Rectangle rect = { shapes[i].pos.x + c * CELL_SIZE, shapes[i].pos.y + r * CELL_SIZE, CELL_SIZE - 2, CELL_SIZE - 2 };
                        DrawRectangleRounded(rect, 0.2f, 4, shapes[i].def.color);

                        Color bright = shapes[i].def.color;
                        bright.r = (bright.r + 255)/2; bright.g = (bright.g + 255)/2; bright.b = (bright.b + 255)/2;
                        DrawRectangleRoundedLines(rect, 0.2f, 4, 2, bright);
                    }
                }
            }
        }

        for (int i = 0; i < MAX_PARTICLES; i++) {
            if (particles[i].active) {
                float alpha = particles[i].life / particles[i].maxLife;
                DrawCircleV(particles[i].pos, 4.0f * alpha, Fade(particles[i].color, alpha));
            }
        }

        EndMode2D();

        DrawRectangle(0, 0, SCREEN_WIDTH, 40, (Color){ 20, 20, 25, 255 }); 
        DrawRectangle(0, 39, SCREEN_WIDTH, 1, (Color){ 40, 40, 50, 255 }); 

        Vector2 mousePos = GetMousePosition();
        Rectangle closeBtn = { SCREEN_WIDTH - 40, 0, 40, 40 };
        if (CheckCollisionPointRec(mousePos, closeBtn)) {
            DrawRectangleRec(closeBtn, N_RED);
            DrawText("X", SCREEN_WIDTH - 26, 10, 20, WHITE);
        } else {
            DrawText("X", SCREEN_WIDTH - 26, 10, 20, LIGHTGRAY);
        }

        DrawText("NEON BLAST", 20, 10, 20, LIGHTGRAY);
        DrawText(TextFormat("SCORE: %i", score), 600, 10, 20, N_YELLOW);

        if (messageTimer > 0) {
            float alpha = (messageTimer > 0.5f) ? 1.0f : (messageTimer * 2.0f);
            int fontSize = (int)(40 * messageScale);
            DrawText(currentMessage, SCREEN_WIDTH/2 - MeasureText(currentMessage, fontSize)/2, 200, fontSize, Fade(N_ORANGE, alpha));
        }

        if (isGameOver) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
            DrawText("SKILL ISSUE!", SCREEN_WIDTH/2 - MeasureText("SKILL ISSUE!", 60)/2, SCREEN_HEIGHT/2 - 60, 60, N_RED);
            DrawText("You got bricked. Press ENTER to redeem yourself", SCREEN_WIDTH/2 - MeasureText("You got bricked. Press ENTER to redeem yourself", 20)/2, SCREEN_HEIGHT/2 + 20, 20, LIGHTGRAY);
        }

        EndDrawing();
    }

    UnloadSound(sndPlace);
    UnloadSound(sndClear);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
