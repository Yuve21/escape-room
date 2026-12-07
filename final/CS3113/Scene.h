#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *player;      // nullptr in text scenes
    Map    *map;         // walls only
    Entity *enemies;
    int     enemyCount;
    Entity *door;        // locked until every task is done
    Entity *banner;      // text scenes only

    Music   bgm;
    float   shakeTimer;  // main.cpp shakes the camera while this is above 0

    bool    playerDied;  // main.cpp takes the life
    SceneID nextSceneID;
};

class Scene
{
protected:
    static constexpr float MUSIC_VOLUME = 0.4f;

    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void processInput() {}   // only levels use this
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    GameState   getState()           const { return mGameState;        }
    Vector2     getOrigin()          const { return mOrigin;           }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
