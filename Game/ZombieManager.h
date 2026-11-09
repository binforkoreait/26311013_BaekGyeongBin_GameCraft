#pragma once
#include "Zombie.h"
#include <vector>

class ZombieManager
{
public:
    static constexpr int WaveCount = 3;
    void StartWave(int wave);
    void Update(float deltaTime, Vec2 target);
    bool Hit(Vec2 from, Vec2 to, Vec2& impact, bool& defeated);
    int Remaining() const;
    const std::vector<Zombie>& Zombies() const;

private:
    std::vector<Zombie> zombies_;
    std::vector<ZombieType> pending_;
    std::size_t next_ = 0;
    float spawnTimer_ = 0;
    float spawnInterval_ = 0;
};
