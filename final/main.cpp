/**
* Author: Yuvraj Chandyok
* Assignment: Escape Room
* Date due: December 7, 2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

/*
    ESCAPE ROOM

    Controls
        ENTER     start game / back to menu
        W A S D   move
        E         use a station or leave it
        A, D      turn the valve (alternate keys)
        SPACE     stop the gauge needle in the green
        1 2 3     skip to a level (debug)
        Q         quit

    Lava floods the room one tile at a time, so finish every task to unlock
    the door and get out. Failing a task makes the lava spread faster, and
    touching lava or any creature costs one of your 3 lives.

    Extra credit effect: the camera shakes for a moment when the lava heats up.

    Assets
        tiles, door, stations - "Tiny Dungeon" by Kenney (www.kenney.nl), CC0
        player and enemies    - "Tiny 16: Basic" by Lanea Zimmerman (Sharm),
                                CC-BY 3.0, opengameart.org/content/tiny-16-basic
        hearts                - "Platformer Art Deluxe" by Kenney, CC0
        lava tile             - drawn for this game
        menu music            - "Retro Game Music Pack" by Juhani Junkala, CC0
        level music           - "Chiptune Adventures" by Juhani Junkala, CC0
        sounds                - "The Essential Retro Video Game Sound Effects
                                Collection" by Juhani Junkala, CC0
        font                  - Kenney Pixel from "Kenney Fonts" by Kenney, CC0
*/

#include "CS3113/TextScene.h"
#include "CS3113/Level1.h"
#include "CS3113/Level2.h"
#include "CS3113/Level3.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120,
              MAX_LIVES     = 3;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f,
                SHAKE_STRENGTH = 6.0f;   // pixels

constexpr Vector2 HEART_SIZE      = { 40.0f, 34.0f },
                  FIRST_HEART_POS = { 40.0f, 35.0f };
constexpr float   HEART_SPACING   = 48.0f;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Camera2D gCamera = {};

Scene                     *gCurrentScene   = nullptr;
SceneID                    gCurrentSceneID = NO_SCENE;
SceneID                    gRequestedScene = NO_SCENE;
std::map<SceneID, Scene *> gScenes         = {};

int gLives = MAX_LIVES;   // shared across levels

Entity *gFullHearts  = nullptr;
Entity *gEmptyHearts = nullptr;

Sound gHurtSound,
      gLevelClearSound,
      gWinSound,
      gLoseSound;

// Function Declarations
void switchToScene(SceneID id);
Vector2 cameraTargetFor(GameState state);
void handleSceneChanges();
void shakeCamera();
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();

    gCurrentSceneID = id;
    gCurrentScene   = gScenes[id];
    gCurrentScene->initialise();

    // snap the camera instead of panning
    gCamera.target = cameraTargetFor(gCurrentScene->getState());
}

// follow the player up and down but stay inside the map
Vector2 cameraTargetFor(GameState state)
{
    if (state.player == nullptr) return ORIGIN;

    float highest = state.map->getTopBoundary()    + ORIGIN.y;
    float lowest  = state.map->getBottomBoundary() - ORIGIN.y;
    float cameraY = state.player->getPosition().y;

    if (cameraY < highest) cameraY = highest;
    if (cameraY > lowest)  cameraY = lowest;

    return { ORIGIN.x, cameraY };
}

void handleSceneChanges()
{
    SceneID   next  = gRequestedScene;
    GameState state = gCurrentScene->getState();

    if (next == NO_SCENE && state.playerDied)
    {
        gLives--;

        if (gLives <= 0)
        {
            next = LOSE;
            PlaySound(gLoseSound);
        }
        else
        {
            next = gCurrentSceneID;   // restart the level
            PlaySound(gHurtSound);
        }
    }
    else if (next == NO_SCENE && state.nextSceneID != NO_SCENE)
    {
        next = state.nextSceneID;
        PlaySound(next == WIN ? gWinSound : gLevelClearSound);
    }

    gRequestedScene = NO_SCENE;

    if (next != NO_SCENE) switchToScene(next);
}

// small wobble that fades out while the level's shake timer runs down
void shakeCamera()
{
    float shake = gCurrentScene->getState().shakeTimer;

    if (shake > 0.0f)
    {
        float strength = SHAKE_STRENGTH * shake / LevelScene::SHAKE_TIME;

        gCamera.offset = {
            ORIGIN.x + strength * sin(shake * 90.0f),
            ORIGIN.y + strength * cos(shake * 70.0f)
        };
    }
    else gCamera.offset = ORIGIN;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Escape Room");
    InitAudioDevice();

    gHurtSound       = LoadSound("assets/game/hurt.wav");
    gLevelClearSound = LoadSound("assets/game/level_clear.wav");
    gWinSound        = LoadSound("assets/game/win.wav");
    gLoseSound       = LoadSound("assets/game/lose.wav");

    // scenes
    gScenes[MENU]    = new TextScene(ORIGIN, "#1E1412", "assets/game/menu.png", { 800.0f, 500.0f });
    gScenes[LEVEL_1] = new Level1(ORIGIN, "#1E1412", LEVEL_2);
    gScenes[LEVEL_2] = new Level2(ORIGIN, "#1E1412", LEVEL_3);
    gScenes[LEVEL_3] = new Level3(ORIGIN, "#1E1412", WIN);
    gScenes[WIN]     = new TextScene(ORIGIN, "#1F3D2A", "assets/game/win.png",  { 800.0f, 220.0f });
    gScenes[LOSE]    = new TextScene(ORIGIN, "#3D1F24", "assets/game/lose.png", { 800.0f, 220.0f });

    // hearts for the lives
    gFullHearts  = new Entity[MAX_LIVES];
    gEmptyHearts = new Entity[MAX_LIVES];

    for (int i = 0; i < MAX_LIVES; i++)
    {
        Vector2 heartPosition = {
            FIRST_HEART_POS.x + i * HEART_SPACING, FIRST_HEART_POS.y
        };

        gFullHearts[i].setTexture("assets/game/heart_full.png");
        gFullHearts[i].setScale(HEART_SIZE);
        gFullHearts[i].setPosition(heartPosition);

        gEmptyHearts[i].setTexture("assets/game/heart_empty.png");
        gEmptyHearts[i].setScale(HEART_SIZE);
        gEmptyHearts[i].setPosition(heartPosition);
    }

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    switchToScene(MENU);

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    // ENTER starts a new game or goes back to the menu, with full lives
    if (IsKeyPressed(KEY_ENTER))
    {
        if (gCurrentSceneID == MENU)
        {
            gLives          = MAX_LIVES;
            gRequestedScene = LEVEL_1;
        }
        else if (gCurrentSceneID == WIN || gCurrentSceneID == LOSE)
        {
            gLives          = MAX_LIVES;
            gRequestedScene = MENU;
        }
    }

    // debug
    if (IsKeyPressed(KEY_ONE))   gRequestedScene = LEVEL_1;
    if (IsKeyPressed(KEY_TWO))   gRequestedScene = LEVEL_2;
    if (IsKeyPressed(KEY_THREE)) gRequestedScene = LEVEL_3;

    // refill lives if we debug jump from the lose screen
    if (gRequestedScene != NO_SCENE && gRequestedScene != MENU && gLives <= 0)
        gLives = MAX_LIVES;

    gCurrentScene->processInput();
}

void update()
{
    // Delta time
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        Vector2 cameraTarget = cameraTargetFor(gCurrentScene->getState());
        panCamera(&gCamera, &cameraTarget);
    }

    gTimeAccumulator = deltaTime;

    shakeCamera();
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);

    gCurrentScene->render();

    EndMode2D();

    // drawn after EndMode2D so they stay on screen
    if (gCurrentScene->getState().player)
        for (int i = 0; i < MAX_LIVES; i++)
        {
            if (i < gLives) gFullHearts[i].render();
            else            gEmptyHearts[i].render();
        }

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gScenes)
        delete entry.second;

    gScenes.clear();

    delete[] gFullHearts;
    delete[] gEmptyHearts;

    UnloadSound(gHurtSound);
    UnloadSound(gLevelClearSound);
    UnloadSound(gWinSound);
    UnloadSound(gLoseSound);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        handleSceneChanges();
        render();
    }

    shutdown();

    return 0;
}
