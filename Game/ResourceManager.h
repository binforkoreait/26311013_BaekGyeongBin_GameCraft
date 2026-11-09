#pragma once
#include <glc2d.h>
#include <filesystem>
#include <string>
#include <vector>
#include "Math2D.h"

class ResourceManager
{
public:
    bool Load();
    void Release();
    void DrawBackground() const;
    void DrawTitleCover() const;
    void DrawStartButton(bool hovered) const;
    void DrawCharacter(int row, int frame, Vec2 feet, bool flip) const;
    void DrawCrosshair(Vec2 center) const;
    void DrawBullet(Vec2 center) const;
    void DrawHeart(Vec2 center, bool filled) const;
    void DrawEffect(Vec2 center, int row, int frame) const;
    void PlayStart() const;
    void PlayHit() const;
    void PlayShot() const;
    void PlayWave() const;

    const std::string& Error() const
    {
        return error_;
    }

private:
    int LoadTexture(const std::filesystem::path& path);
    void DrawIcon(const RECT& source, Vec2 center, Vec2 size) const;
    void PlaySound(int id) const;
    int background_ = -1, titleCover_ = -1, button_ = -1, characters_ = -1, hud_ = -1, startSound_ = -1;
    int effects_ = -1, music_ = -1, hit_ = -1, shot_ = -1, wave_ = -1;
    std::vector<int> textures_;
    std::string error_;
};
