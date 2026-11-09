#pragma once
#include "GameInput.h"
#include "GameTime.h"
#include "GameStateController.h"
#include "GameRenderer.h"

class Game
{
public:
    bool Initialize();
    void Shutdown();
    int Update();
    int Render() const;

private:
    void Reset();
    void UpdateCombat(float dt);
    ResourceManager resources_;
    Player player_;
    ZombieManager zombies_;
    GameInput input_;
    GameTime time_;
    GameStateController state_;
    GameRenderer renderer_;
    Bounds bounds_;
    MatchStatus match_;
    std::vector<Bullet> bullets_;
    std::vector<CombatEffect> effects_;
    float damageCooldown_ = 0;
    float fireCooldown_ = 0;
};
