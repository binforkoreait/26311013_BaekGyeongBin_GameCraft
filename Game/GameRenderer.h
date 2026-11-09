#pragma once
#include "Player.h"
#include "ZombieManager.h"
#include "ResourceManager.h"
#include "GameStateController.h"

struct Bullet
{
    Vec2 position;
    Vec2 velocity;
};

struct CombatEffect
{
    Vec2 position;
    int row;
    float age = 0;
};

enum class MatchPhase { Ready, Combat, Intermission, Won, Lost };

struct MatchStatus
{
    MatchPhase phase = MatchPhase::Ready;
    int wave = 1;
    int health = 5;
    int kills = 0;
    float survival = 0;
    float nextWaveIn = 0;
};

class GameRenderer
{
public:
    static bool IsStartButtonHovered(Vec2 mouse)
    {
        return mouse.x >= 90 && mouse.x < 390 && mouse.y >= 390 && mouse.y < 464;
    }
    bool Initialize();
    void Render(const ResourceManager& resources, const Player& player,
                const ZombieManager& zombies, const GameStateController& state, Vec2 mouse,
                const MatchStatus& match, const std::vector<Bullet>& bullets,
                const std::vector<CombatEffect>& effects, bool showPlayer) const;

private:
    int titleFont_ = -1;
    int coverFont_ = -1;
    int textFont_ = -1;
};
