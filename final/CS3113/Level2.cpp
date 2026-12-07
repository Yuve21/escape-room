/**
* Author: Yuvraj Chandyok
* Assignment: Escape Room
* Date due: December 7, 2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Level2.h"

Level2::Level2() : LevelScene{} {}

Level2::Level2(Vector2 origin, const char *bgHexCode, SceneID nextLevel)
    : LevelScene{ origin, bgHexCode, nextLevel }
{}

void Level2::initialise()
{
    resetRoom();

    mGameState.bgm = LoadMusicStream("assets/game/level2.ogg");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    // faster lava, more taps and a narrow green zone
    mSpreadIntervals[0] = 1.7f;   // orange
    mSpreadIntervals[1] = 1.1f;   // red
    mSpreadIntervals[2] = 0.7f;   // violet
    mValveTapsNeeded    = 14;
    mValveTimeLimit     = 6.0f;
    mGaugeSwingSpeed    = 2.6f;
    mGaugeHitsNeeded    = 3;
    mNarrowGauge        = true;

    createMap(LEVEL_COLUMNS, LEVEL_ROWS, mLevelData);
    createPlayer(PLAYER_START_COL, PLAYER_START_ROW);
    createDoor(DOOR_COL, DOOR_ROW);

    // two cracks in the bottom room
    addLavaSource(14, 10);
    addLavaSource(18, 10);

    // station, task, tile column, tile row
    createStations(NUMBER_OF_TASKS);
    setUpStation(0, VALVE_TASK,  4, 10);
    setUpStation(1, GAUGE_TASK,  2, 2);
    setUpStation(2, VALVE_TASK, 15, 6);

    // enemy, AI type, tile column, tile row, patrol tiles
    createEnemies(NUMBER_OF_ENEMIES);
    setUpEnemy(0, WANDERER, 10, 2, 4.0f);   // walls on both sides turn it around
    setUpEnemy(1, FOLLOWER, 16, 9, 0.0f);   // wakes up when the first task starts

    createInterface();
    showTitle("assets/game/title2.png");
}
