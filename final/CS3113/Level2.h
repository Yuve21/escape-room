#ifndef LEVEL2_H
#define LEVEL2_H

#include "LevelScene.h"

/*
    Level 2 (. floor, W wall, D door, P player, G gauge, V valve, L lava, ~ slime, B bat)

    WWWWWWWWWWWWWWWWDWWW
    W.......W..........W
    W.G.....W~~~~W.....W
    W............W.....W
    WWWWWWWWWWWWWWWWW..W
    W..................W
    W......P.......V...W
    W..................W
    W..WWWWWWWWWWWWWWWWW
    W...............B..W
    W...V.........L...LW
    WWWWWWWWWWWWWWWWWWWW
*/
class Level2 : public LevelScene
{
public:
    static constexpr int LEVEL_COLUMNS     = 20,
                         LEVEL_ROWS        = 12,
                         PLAYER_START_COL  = 7,
                         PLAYER_START_ROW  = 6,
                         DOOR_COL          = 16,
                         DOOR_ROW          = 0,
                         NUMBER_OF_TASKS   = 3,
                         NUMBER_OF_ENEMIES = 2;

private:
    unsigned int mLevelData[LEVEL_COLUMNS * LEVEL_ROWS] = {
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 4,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
    };

public:
    Level2();
    Level2(Vector2 origin, const char *bgHexCode, SceneID nextLevel);

    void initialise() override;
};

#endif // LEVEL2_H
