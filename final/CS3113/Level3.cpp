/**
* Author: Yuvraj Chandyok
* Assignment: Escape Room
* Date due: December 7, 2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Level3.h"

Level3::Level3() : LevelScene{} {}

Level3::Level3(Vector2 origin, const char *bgHexCode, SceneID nextLevel)
    : LevelScene{ origin, bgHexCode, nextLevel }
{}

void Level3::initialise()
{
    resetRoom();

    mGameState.bgm = LoadMusicStream("assets/game/level3.ogg");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    // hardest level, fastest lava and needle
    mSpreadIntervals[0] = 1.5f;   // orange
    mSpreadIntervals[1] = 0.95f;  // red
    mSpreadIntervals[2] = 0.6f;   // violet
    mValveTapsNeeded    = 16;
    mValveTimeLimit     = 6.0f;
    mGaugeSwingSpeed    = 3.0f;
    mGaugeHitsNeeded    = 3;
    mNarrowGauge        = true;

    createMap(LEVEL_COLUMNS, LEVEL_ROWS, mLevelData);
    createPlayer(PLAYER_START_COL, PLAYER_START_ROW);
    createDoor(DOOR_COL, DOOR_ROW);

    // the lava starts inside the core and leaks out the bottom left
    addLavaSource(15, 5);
    addLavaSource(15, 7);

    // station, task, tile column, tile row
    createStations(NUMBER_OF_TASKS);
    setUpStation(0, VALVE_TASK,  1, 4);
    setUpStation(1, GAUGE_TASK, 18, 4);
    setUpStation(2, VALVE_TASK, 13, 1);
    setUpStation(3, GAUGE_TASK,  7, 1);

    // enemy, AI type, tile column, tile row, patrol tiles
    createEnemies(NUMBER_OF_ENEMIES);
    setUpEnemy(0, WANDERER, 10, 3, 5.0f);
    setUpEnemy(1, FOLLOWER,  8, 6, 0.0f);   // wakes up when the first task starts
    setUpEnemy(2, LERPER,   18, 10, 0.0f);  // flies through walls

    createInterface();
    showTitle("assets/game/title3.png");
}
