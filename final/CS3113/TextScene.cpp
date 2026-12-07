/**
* Author: Yuvraj Chandyok
* Assignment: Escape Room
* Date due: December 7, 2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "TextScene.h"

TextScene::TextScene()
    : Scene{ { 0.0f, 0.0f }, "#000000" }, mBannerFilepath{ nullptr },
      mBannerScale{ 0.0f, 0.0f }
{}

TextScene::TextScene(Vector2 origin, const char *bgHexCode,
                     const char *bannerFilepath, Vector2 bannerScale)
    : Scene{ origin, bgHexCode }, mBannerFilepath{ bannerFilepath },
      mBannerScale{ bannerScale }
{}

TextScene::~TextScene() { shutdown(); }

void TextScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.playerDied  = false;

    mGameState.bgm = LoadMusicStream("assets/game/music.ogg");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    mGameState.banner = new Entity(
        mOrigin,                          // position
        mBannerScale,                     // scale
        mBannerFilepath,                  // texture file address
        NONE                              // entity type
    );
}

// only the music, main.cpp handles ENTER
void TextScene::update(float /* deltaTime */)
{
    UpdateMusicStream(mGameState.bgm);
}

void TextScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.banner->render();
}

void TextScene::shutdown()
{
    delete mGameState.banner;
    mGameState.banner = nullptr;

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
