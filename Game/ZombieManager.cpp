#include "ZombieManager.h"

namespace
{
constexpr float Dot(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}
}

void ZombieManager::StartWave(int wave)
{
    zombies_.clear();
    pending_.clear();
    next_ = 0;
    spawnTimer_ = 0;
    const float intervals[]{1.2f, 0.9f, 0.7f};
    const int normalCounts[]{8, 10, 12};
    spawnInterval_ = intervals[wave - 1];
    for (int i = 0; i < normalCounts[wave - 1]; ++i)
    {
        pending_.push_back(ZombieType::Normal);
        if (wave >= 2 && i % 2 == 1)
        {
            pending_.push_back(ZombieType::Fast);
        }
        if (wave == 3 && i % 3 == 2)
        {
            pending_.push_back(ZombieType::Heavy);
        }
    }
}

void ZombieManager::Update(float deltaTime, Vec2 target)
{
    spawnTimer_ -= deltaTime;
    if (next_ < pending_.size() && spawnTimer_ <= 0)
    {
        const Vec2 points[]{{135, 155}, {1145, 575}, {1145, 155}, {135, 575}};
        Vec2 spawn = points[next_ % 4];
        if ((spawn - target).Length() < 200)
        {
            spawn = points[(next_ + 1) % 4];
        }
        zombies_.emplace_back(pending_[next_++], spawn);
        spawnTimer_ += spawnInterval_;
    }
    for (auto& zombie : zombies_)
    {
        zombie.Update(deltaTime, target);
    }
}

int ZombieManager::Remaining() const
{
    return static_cast<int>(zombies_.size() + pending_.size() - next_);
}

bool ZombieManager::Hit(Vec2 from, Vec2 to, Vec2& impact, bool& defeated)
{
    const Vec2 segment = to - from;
    const float lengthSquared = Dot(segment, segment);
    constexpr float radius = 26.0f;
    auto firstHit = zombies_.end();
    float firstTime = 2.0f;
    for (auto zombie = zombies_.begin(); zombie != zombies_.end(); ++zombie)
    {
        const Vec2 offset = from - (zombie->Position() + Vec2{0, -36});
        const float distanceSquared = Dot(offset, offset) - radius * radius;
        float hitTime = 0;
        if (distanceSquared > 0)
        {
            const float projection = Dot(offset, segment);
            const float discriminant = projection * projection - lengthSquared * distanceSquared;
            if (lengthSquared <= 0 || projection >= 0 || discriminant < 0)
            {
                continue;
            }
            hitTime = (-projection - std::sqrt(discriminant)) / lengthSquared;
        }
        if (hitTime <= 1 && hitTime < firstTime)
        {
            firstHit = zombie;
            firstTime = hitTime;
        }
    }
    if (firstHit == zombies_.end())
    {
        return false;
    }
    impact = from + segment * firstTime;
    defeated = firstHit->Hit();
    if (defeated)
    {
        zombies_.erase(firstHit);
    }
    return true;
}

const std::vector<Zombie>& ZombieManager::Zombies() const
{
    return zombies_;
}
