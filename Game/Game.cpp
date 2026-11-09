#include "Game.h"
#include <cstdio>

bool Game::Initialize()
{
    if (!resources_.Load())
    {
        std::fprintf(stderr, "%s\n", resources_.Error().c_str());
        MessageBoxA(g2_GetHwnd(), resources_.Error().c_str(), "Resource error",
                    MB_OK | MB_ICONERROR);
        return false;
    }
    if (!renderer_.Initialize())
    {
        return false;
    }
    Reset();
    time_.Reset();
    return true;
}

void Game::Shutdown()
{
    resources_.Release();
}

void Game::Reset()
{
    match_ = {};
    damageCooldown_ = fireCooldown_ = 0;
    bullets_.clear();
    effects_.clear();
    player_.Reset();
    zombies_.StartWave(match_.wave);
    state_.Reset();
}

int Game::Update()
{
    time_.Update();
    if (GetForegroundWindow() != g2_GetHwnd())
    {
        return 0;
    }
    input_.Update();
    if ((match_.phase == MatchPhase::Ready &&
         (input_.Pressed(VK_RETURN) ||
          (input_.Clicked() && GameRenderer::IsStartButtonHovered(input_.Mouse())))) ||
        (match_.phase != MatchPhase::Ready && input_.Pressed('R')))
    {
        Reset();
        match_.phase = MatchPhase::Combat;
        resources_.PlayStart();
        return 0;
    }
    const bool inProgress = match_.phase == MatchPhase::Combat ||
                            match_.phase == MatchPhase::Intermission;
    if (inProgress && input_.Pressed(VK_ESCAPE))
    {
        state_.TogglePause();
        return 0;
    }
    if (state_.IsPaused())
    {
        return 0;
    }
    const float dt = time_.DeltaTime();
    for (auto& effect : effects_)
    {
        effect.age += dt;
    }
    effects_.erase(std::remove_if(effects_.begin(), effects_.end(), [](const CombatEffect& effect)
    {
        return effect.age >= 0.24f;
    }), effects_.end());
    if (!inProgress)
    {
        return 0;
    }
    match_.survival += dt;
    player_.Update(dt, input_.Movement(), input_.Mouse(), bounds_);
    if (match_.phase == MatchPhase::Intermission)
    {
        match_.nextWaveIn -= dt;
        if (match_.nextWaveIn <= 0)
        {
            zombies_.StartWave(++match_.wave);
            match_.phase = MatchPhase::Combat;
        }
        return 0;
    }
    UpdateCombat(dt);
    return 0;
}

void Game::UpdateCombat(float dt)
{
    zombies_.Update(dt, player_.Position());
    damageCooldown_ = std::max(0.0f, damageCooldown_ - dt);
    fireCooldown_ = std::max(-dt, fireCooldown_ - dt);
    for (const auto& zombie : zombies_.Zombies())
    {
        if (damageCooldown_ <= 0 && (zombie.Position() - player_.Position()).Length() < 34.0f)
        {
            --match_.health;
            damageCooldown_ = 1.0f;
            resources_.PlayHit();
            break;
        }
    }
    if (match_.health == 0)
    {
        bullets_.clear();
        match_.phase = MatchPhase::Lost;
        return;
    }

    const Vec2 origin = player_.Position() + Vec2{0, -36};
    const Vec2 aim = (input_.Mouse() - origin).Normalized();
    if (input_.Firing() && fireCooldown_ <= 0 && aim.Length() > 0)
    {
        bullets_.push_back({origin, aim * 650.0f});
        effects_.push_back({origin + aim * 24, 0});
        fireCooldown_ += 0.25f;
        resources_.PlayShot();
    }
    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(), [&](Bullet& bullet)
    {
        const Vec2 next = bullet.position + bullet.velocity * dt;
        Vec2 impact;
        bool defeated = false;
        if (zombies_.Hit(bullet.position, next, impact, defeated))
        {
            effects_.push_back({impact, defeated ? 2 : 1});
            match_.kills += defeated;
            return true;
        }
        bullet.position = next;
        return next.x < 0 || next.x >= 1280 || next.y < 0 || next.y >= 720;
    }), bullets_.end());

    if (zombies_.Remaining() == 0)
    {
        bullets_.clear();
        fireCooldown_ = damageCooldown_ = 0;
        resources_.PlayWave();
        if (match_.wave == ZombieManager::WaveCount)
        {
            match_.phase = MatchPhase::Won;
        }
        else
        {
            match_.phase = MatchPhase::Intermission;
            match_.nextWaveIn = 3.0f;
        }
    }
}

int Game::Render() const
{
    const bool showPlayer = static_cast<int>(damageCooldown_ * 12) % 2 == 0 ||
                            match_.phase != MatchPhase::Combat;
    renderer_.Render(resources_, player_, zombies_, state_, input_.Mouse(), match_, bullets_,
                     effects_, showPlayer);
    return 0;
}
