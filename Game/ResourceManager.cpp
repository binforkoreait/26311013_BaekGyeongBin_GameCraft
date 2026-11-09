#include "ResourceManager.h"

namespace
{
std::string MultibytePath(const std::filesystem::path& path)
{
    const auto& wide = path.native();
    const int size = WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size == 0)
    {
        return {};
    }
    std::string result(size, '\0');
    if (WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, result.data(), size, nullptr, nullptr) == 0)
    {
        return {};
    }
    result.pop_back();
    return result;
}
}

int ResourceManager::LoadTexture(const std::filesystem::path& path)
{
    const auto filename = MultibytePath(path);
    const int id = g2_TextureLoad(filename.c_str(), 0);
    if (id >= 0)
    {
        textures_.push_back(id);
    }
    else
    {
        error_ = "Cannot load texture: " + filename;
    }
    return id;
}

bool ResourceManager::Load()
{
    wchar_t module[32768]{};
    const DWORD size = GetModuleFileNameW(nullptr, module, 32768);
    if (size == 0 || size >= 32768)
    {
        error_ = "Cannot locate executable directory.";
        return false;
    }
    const auto root = std::filesystem::path(module).parent_path() / "Resources";
    const auto images = root / "Images" / "LastZone";
    button_ = LoadTexture(images / "ui_solid_v1.png");
    if (button_ < 0)
    {
        return false;
    }
    titleCover_ = LoadTexture(images / "title_cover_v1.png");
    if (titleCover_ < 0)
    {
        return false;
    }
    background_ = LoadTexture(images / "arena_v1.png");
    if (background_ < 0)
    {
        return false;
    }
    characters_ = LoadTexture(images / "characters_walk_v1.png");
    if (characters_ < 0)
    {
        return false;
    }
    hud_ = LoadTexture(images / "hud_icons_v1.png");
    if (hud_ < 0)
    {
        return false;
    }
    effects_ = LoadTexture(images / "combat_effects_v1.png");
    if (effects_ < 0)
    {
        return false;
    }
    startSound_ = g2_SoundLoad(MultibytePath(root / "Sounds" / "start.wav").c_str());
    music_ = g2_SoundLoad(MultibytePath(root / "Sounds" / "bgm.wav").c_str());
    hit_ = g2_SoundLoad(MultibytePath(root / "Sounds" / "hit.wav").c_str());
    shot_ = g2_SoundLoad(MultibytePath(root / "Sounds" / "shot.wav").c_str());
    wave_ = g2_SoundLoad(MultibytePath(root / "Sounds" / "wave.wav").c_str());
    if (music_ >= 0)
    {
        g2_SoundPlay(music_, true);
    }
    return true;
}

void ResourceManager::Release()
{
    for (int* id : {&music_, &hit_, &startSound_, &shot_, &wave_})
    {
        if (*id >= 0)
        {
            g2_SoundStop(*id);
            g2_SoundRelease(*id);
            *id = -1;
        }
    }
    for (int id : textures_)
    {
        g2_TextureRelease(id);
    }
    textures_.clear();
    background_ = titleCover_ = button_ = characters_ = hud_ = effects_ = -1;
}

void ResourceManager::DrawBackground() const
{
    const VEC2 position(0, 0);
    const VEC2 scale(1280.0f / g2_TextureWidth(background_),
                     720.0f / g2_TextureHeight(background_));
    g2_Draw2D(background_, nullptr, &position, &scale);
}

void ResourceManager::DrawTitleCover() const
{
    const VEC2 position(0, 0);
    const VEC2 scale(1280.0f / g2_TextureWidth(titleCover_),
                     720.0f / g2_TextureHeight(titleCover_));
    g2_Draw2D(titleCover_, nullptr, &position, &scale);
}

void ResourceManager::DrawStartButton(bool hovered) const
{
    const RECT pixel{0, 0, 1, 1};
    const VEC2 position(90, 390), size(300, 74);
    g2_Draw2D(button_, &pixel, &position, &size, nullptr, 0,
              hovered ? 0xFFFFD18C : 0xFFFFBD68);
    const VEC2 inset(92, 392), innerSize(296, 70);
    g2_Draw2D(button_, &pixel, &inset, &innerSize, nullptr, 0,
              hovered ? 0xFF39434B : 0xFF16212C);
}

void ResourceManager::DrawCharacter(int row, int frame, Vec2 feet, bool flip) const
{
    const int w = g2_TextureWidth(characters_);
    const auto edge = [](int index, int size)
    {
        return (index * size + 2) / 4;
    };
    // Measured row gutters prevent a neighbouring zombie head from leaking in.
    const int rowTop[]{10, 294, 612, 892};
    const int rowBottom[]{285, 600, 892, 1230};
    const RECT source{edge(frame, w), rowTop[row], edge(frame + 1, w), rowBottom[row]};
    const VEC2 position(feet.x - 48, feet.y - 90);
    const VEC2 scale((flip ? -96.0f : 96.0f) / (source.right - source.left),
                     96.0f / (source.bottom - source.top));
    g2_Draw2D(characters_, &source, &position, &scale);
}

void ResourceManager::DrawIcon(const RECT& source, Vec2 center, Vec2 size) const
{
    const VEC2 position(center.x - size.x / 2, center.y - size.y / 2);
    const VEC2 scale(size.x / (source.right - source.left), size.y / (source.bottom - source.top));
    g2_Draw2D(hud_, &source, &position, &scale);
}

void ResourceManager::DrawCrosshair(Vec2 center) const
{
    DrawIcon({940, 290, 1225, 595}, center, {32, 32});
}

void ResourceManager::DrawBullet(Vec2 center) const
{
    DrawIcon({650, 370, 925, 530}, center, {18, 10});
}

void ResourceManager::DrawHeart(Vec2 center, bool filled) const
{
    const RECT full{25, 305, 315, 585}, empty{335, 305, 620, 585};
    DrawIcon(filled ? full : empty, center, {28, 27});
}

void ResourceManager::DrawEffect(Vec2 center, int row, int frame) const
{
    const int edges[]{0, 314, 627, 941, 1254};
    const RECT source{edges[frame], edges[row], edges[frame + 1], edges[row + 1]};
    const VEC2 position(center.x - 32, center.y - 32);
    const VEC2 scale(64.0f / (source.right - source.left), 64.0f / (source.bottom - source.top));
    g2_Draw2D(effects_, &source, &position, &scale);
}

void ResourceManager::PlaySound(int id) const
{
    if (id >= 0)
    {
        g2_SoundReset(id);
        g2_SoundPlay(id);
    }
}

void ResourceManager::PlayStart() const
{
    PlaySound(startSound_);
}

void ResourceManager::PlayHit() const
{
    PlaySound(hit_);
}

void ResourceManager::PlayShot() const
{
    PlaySound(shot_);
}

void ResourceManager::PlayWave() const
{
    PlaySound(wave_);
}
