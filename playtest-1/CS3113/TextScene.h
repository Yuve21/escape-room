#ifndef TEXTSCENE_H
#define TEXTSCENE_H

#include "Scene.h"

// background color plus one text image (menu, win, lose)
class TextScene : public Scene
{
private:
    const char *mBannerFilepath;
    Vector2     mBannerScale;

public:
    TextScene();
    TextScene(Vector2 origin, const char *bgHexCode,
              const char *bannerFilepath, Vector2 bannerScale);
    ~TextScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // TEXTSCENE_H
