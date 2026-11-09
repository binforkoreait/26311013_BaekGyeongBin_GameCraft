#include "GameTime.h"
#include <algorithm>
#include <thread>

void GameTime::Reset()
{
    previous_ = std::chrono::steady_clock::now();
    deltaTime_ = 0;
}

void GameTime::Update()
{
    constexpr auto frameDuration = std::chrono::microseconds(16667);
    std::this_thread::sleep_until(previous_ + frameDuration);
    const auto current = std::chrono::steady_clock::now();
    deltaTime_ = std::clamp(std::chrono::duration<float>(current - previous_).count(), 0.0f, 0.05f);
    previous_ = current;
}

float GameTime::DeltaTime() const
{
    return deltaTime_;
}
