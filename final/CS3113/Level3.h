#ifndef LEVEL3_H
#define LEVEL3_H

#include "LevelScene.h"

/*
    Level 3 (. floor, W wall, D door, P player, G gauge, V valve, L lava, ~ slime, B bat, O ghost)

    WWWWWWWWWWDWWWWWWWWW
    W......G.....V.....W
    W.........P........W
    W....~~~~~~~~~~~...W
    WV.WWWWWWWWWWWWWW.GW
    W..W...........LW..W
    W..W....B.......W..W
    W..W...........LW..W
    W..W..WWWWWWWWWWW..W
    W..................W
    W.................OW
    WWWWWWWWWWWWWWWWWWWW
*/
class Level3 : public LevelScene
{
public:
    static constexpr int LEVEL_COLUMNS     = 20,
                         LEVEL_ROWS        = 12,
                         PLAYER_START_COL  = 10,
                         PLAYER_START_ROW  = 2,
                         DOOR_COL          = 10,
                         DOOR_ROW          = 0,
                         NUMBER_OF_TASKS   = 4,
                         NUMBER_OF_ENEMIES = 3;

private:
    unsigned int mLevelData[LEVEL_COLUMNS * LEVEL_ROWS] = {
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 4,
        4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 4,
        4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 4,
        4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 4,
        4, 0, 0, 4, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
    };

public:
    Level3();
    Level3(Vector2 origin, const char *bgHexCode, SceneID nextLevel);

    void initialise() override;
};

#endif // LEVEL3_H
