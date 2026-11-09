#include "GameRenderer.h"
#include <algorithm>
#include <cstdio>

bool GameRenderer::Initialize()
{
    titleFont_ = g2_FontCreate("Arial", 56);
    coverFont_ = g2_FontCreate("Arial", 100);
    textFont_ = g2_FontCreate("Arial", 24);
    return titleFont_ >= 0 && coverFont_ >= 0 && textFont_ >= 0;
}

void GameRenderer::Render(const ResourceManager& resources, const Player& player,
                          const ZombieManager& zombies, const GameStateController& state,
                          Vec2 mouse, const MatchStatus& match, const std::vector<Bullet>& bullets,
                          const std::vector<CombatEffect>& effects, bool showPlayer) const
{
    if (match.phase == MatchPhase::Ready)
    {
        resources.DrawTitleCover();
        g2_FontDrawText(coverFont_, {84, 208}, 0xFF080E18, "LAST ZONE");
        g2_FontDrawText(coverFont_, {80, 204}, 0xFFF4F0E5, "LAST ZONE");
        const bool hovered = IsStartButtonHovered(mouse);
        resources.DrawStartButton(hovered);
        g2_FontDrawText(textFont_, {157, 412}, hovered ? 0xFFFFFFFF : 0xFFFFBD68,
                        "START GAME  >");
        return;
    }
    resources.DrawBackground();
    const auto message = [&](const char* title, const char* detail, DWORD color)
    {
        g2_FontDrawText(titleFont_, {392, 272}, 0xFF171B20, "%s", title);
        g2_FontDrawText(titleFont_, {389, 269}, color, "%s", title);
        g2_FontDrawText(textFont_, {391, 341}, 0xFF171B20, "%s", detail);
        g2_FontDrawText(textFont_, {389, 339}, 0xFFFFFFFF, "%s", detail);
    };
    struct Sprite
    {
        Vec2 position;
        int row;
        int frame;
        bool flip;
    };

    std::vector<Sprite> sprites;
    if (showPlayer)
    {
        sprites.push_back({player.Position(), 0, player.Frame(), player.FacingLeft()});
    }
    for (const auto& zombie : zombies.Zombies())
    {
        sprites.push_back(
            {zombie.Position(), zombie.SpriteRow(), zombie.Frame(), zombie.FacingLeft()});
    }
    std::sort(sprites.begin(), sprites.end(),
              [](const Sprite& first, const Sprite& second)
              {
                  return first.position.y < second.position.y;
              });
    for (const auto& sprite : sprites)
    {
        resources.DrawCharacter(sprite.row, sprite.frame, sprite.position, sprite.flip);
    }
    for (const auto& bullet : bullets)
    {
        resources.DrawBullet(bullet.position);
    }
    for (const auto& effect : effects)
    {
        resources.DrawEffect(effect.position, effect.row, std::min(3, int(effect.age / 0.06f)));
    }
    for (int i = 0; i < 5; ++i)
    {
        resources.DrawHeart({125.0f + i * 31, 46}, i < match.health);
    }
    g2_FontDrawText(textFont_, {300, 30}, 0xFFFFFFFF,
                    "WAVE %d/%d   LEFT %d   KILLS %d   TIME %.1fs",
                    match.wave, ZombieManager::WaveCount, zombies.Remaining(), match.kills, match.survival);
    if (match.phase == MatchPhase::Lost || match.phase == MatchPhase::Won)
    {
        const bool won = match.phase == MatchPhase::Won;
        message(won ? "ZONE CLEARED" : "GAME OVER", "R  Play again", won ? 0xFF9DEBA9 : 0xFFFF8080);
    }
    else if (state.IsPaused())
    {
        message("PAUSED", "ESC  Resume   |   R  Restart", 0xFFFFD580);
    }
    else if (match.phase == MatchPhase::Intermission)
    {
        char detail[64];
        std::snprintf(detail, sizeof(detail), "Wave %d starts in %d", match.wave + 1,
                      int(std::ceil(match.nextWaveIn)));
        message("WAVE CLEAR", detail, 0xFFFFD580);
    }
    else
    {
        resources.DrawCrosshair(mouse);
    }
}
