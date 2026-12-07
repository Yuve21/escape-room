#ifndef LEVELSCENE_H
#define LEVELSCENE_H

#include "Scene.h"
#include "ShaderProgram.h"

enum TaskType { VALVE_TASK, GAUGE_TASK };

// shared code for every level, each level only writes initialise()
class LevelScene : public Scene
{
public:
    static constexpr float TILE_DIMENSION   = 50.0f,
                           PLAYER_SIZE      = 50.0f,
                           STATION_SIZE     = 50.0f,
                           INTERACT_RANGE   = 75.0f,  // range for pressing E
                           LAVA_GROW_TIME   = 0.35f,  // time for a new lava tile to grow
                           BANNER_TIME      = 1.6f,
                           TITLE_TIME       = 3.0f,
                           SHAKE_TIME       = 0.4f,   // camera shake when the lava heats up
                           GHOST_LERP       = 0.25f,
                           STEP_TIME        = 0.3f,
                           GAUGE_SWING      = 70.0f,  // degrees each way
                           WIDE_ZONE_HALF   = 16.0f,  // matches zone_wide.png
                           NARROW_ZONE_HALF = 9.0f;   // matches zone_narrow.png

    static constexpr int   TILESET_COLUMNS = 4,
                           TILESET_ROWS    = 1,
                           WALL_TILE       = 4,      // 1-3 are floor tiles
                           MAX_CELLS       = 400,    // 20 x 20 max
                           MAX_STATIONS    = 6,
                           MAX_HEAT        = 2,      // orange, red, violet
                           PLAYER_SPEED    = 180,
                           WANDERER_SPEED  = 70,
                           FOLLOWER_SPEED  = 45;   // a bit faster than the lava spreads

protected:
    SceneID mNextLevel;

    // difficulty, each level sets these
    float mSpreadIntervals[MAX_HEAT + 1] = { 2.0f, 1.3f, 0.8f }; // seconds per lava step
    int   mValveTapsNeeded  = 12;
    float mValveTimeLimit   = 6.0f;
    float mGaugeSwingSpeed  = 2.2f;
    int   mGaugeHitsNeeded  = 2;
    bool  mNarrowGauge      = false;

    // room
    Map                      *mFloor = nullptr;   // not solid
    std::vector<unsigned int> mFloorData;
    int                       mDoorColumn = 0,
                              mDoorRow    = 0;
    bool                      mDoorUnlocked = false;
    Entity                   *mOpenDoor     = nullptr;

    // lava
    float   mLavaAge[MAX_CELLS];   // -1 means no lava
    float   mSpreadTimer = 0.0f;
    int     mHeat        = 0;
    Entity *mLavaTile    = nullptr; // reused for every cell
    ShaderProgram mLavaShader;

    // stations
    Entity  *mStations     = nullptr;
    int      mStationCount = 0;
    TaskType mStationTypes[MAX_STATIONS];
    bool     mStationDone[MAX_STATIONS];
    int      mNearStation  = -1;   // in range, -1 if none
    int      mOpenStation  = -1;   // panel open, -1 if none

    // current task progress
    float mTaskTimer    = 0.0f;
    int   mValveTaps    = 0;
    int   mLastValveKey = 0;
    float mGaugeTime    = 0.0f;
    int   mGaugeHits    = 0;
    int   mZoneIndex    = 0;

    // overlays
    Entity *mStationOnTop = nullptr,   // glow on finished stations
           *mKeyPrompt    = nullptr,
           *mIconOff      = nullptr,   // corner task icons
           *mIconOn       = nullptr,
           *mValvePanel   = nullptr,
           *mGaugePanel   = nullptr,
           *mValveWheel   = nullptr,
           *mGaugeDial    = nullptr,
           *mGaugeZone    = nullptr,
           *mGaugeNeedle  = nullptr,
           *mBarBack      = nullptr,
           *mBarGreen     = nullptr,
           *mBarOrange    = nullptr,
           *mHotterBanner = nullptr,
           *mDoneBanner   = nullptr,
           *mOpenBanner   = nullptr,
           *mTitleBanner  = nullptr,
           *mShownBanner  = nullptr;   // nullptr if no banner
    float   mBannerTimer  = 0.0f;

    // sounds
    bool  mSoundsLoaded = false;
    Sound mOpenSound, mCrankSound, mHitSound, mHotterSound,
          mTaskDoneSound, mDoorSound, mStepSound;
    float mStepTimer = 0.0f;

    // setup
    void resetRoom();
    void createMap(int columns, int rows, unsigned int *levelData);
    void createPlayer(int column, int row);
    void createDoor(int column, int row);
    void addLavaSource(int column, int row);
    void createStations(int count);
    void setUpStation(int index, TaskType type, int column, int row);
    void createEnemies(int count);
    void setUpEnemy(int index, AIType type, int column, int row, float patrolTiles);
    void createInterface();
    void showTitle(const char *filepath);

    // gameplay
    void spreadLava();
    bool isLavaAt(Vector2 position) const;
    void openTask(int station);
    void closeTask();
    void taskInput();
    void updateTask(float deltaTime);
    void completeTask();
    void heatUp();
    void showBanner(Entity *banner);
    void drawBar(Entity *fill, float fraction, Vector2 centre, float width);
    float gaugeAngle() const;
    float zoneAngle() const;

    Vector2 tileCentre(int column, int row) const;
    int     cellIndex(int column, int row) const;

public:
    LevelScene();
    LevelScene(Vector2 origin, const char *bgHexCode, SceneID nextLevel);
    ~LevelScene();

    void processInput() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // LEVELSCENE_H
