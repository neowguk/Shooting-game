#pragma once

#include <SFML/Graphics.hpp>

#include <algorithm>

class BossPhase2 {
public:
    static constexpr int MaxHealth = 80;

    // Boss.hpp의 makeConfig()가 참조하므로 남겨 둔다.
    // 실제 레이저 타이밍은 아래 세 가지 시간 설정으로 관리한다.
    static constexpr float ShotInterval = 0.1f;

    bool updateLaser(
        float dt,
        sf::Vector2f bossOrigin,
        const sf::FloatRect& playerHitbox,
        sf::Vector2f arenaSize
    ) {
        topY_ = bossOrigin.y;
        height_ = std::max(0.f, arenaSize.y - topY_);

        if (stage_ == Stage::Idle) {
            beginWarning(playerHitbox, arenaSize.x);
        } else {
            remaining_ -= dt;

            if (remaining_ <= 0.f) {
                switch (stage_) {
                    case Stage::Warning:
                        stage_ = Stage::Firing;
                        remaining_ = FireTime;
                        break;

                    case Stage::Firing:
                        stage_ = Stage::Cooldown;
                        remaining_ = CooldownTime;
                        break;

                    case Stage::Cooldown:
                        beginWarning(playerHitbox, arenaSize.x);
                        break;

                    case Stage::Idle:
                        break;
                }
            }
        }

        return stage_ == Stage::Firing &&
               beamBounds(BeamWidth).findIntersection(playerHitbox).has_value();
    }

    void drawLaser(sf::RenderTarget& target) const {
        if (height_ <= 0.f) {
            return;
        }

        if (stage_ == Stage::Warning) {
            drawStrip(target, WarningWidth, sf::Color{255, 65, 85, 190});
        } else if (stage_ == Stage::Firing) {
            drawStrip(target, BeamWidth, sf::Color{245, 25, 75});
            drawStrip(target, BeamWidth * 0.45f, sf::Color{255, 210, 230});
        }
    }

private:
    enum class Stage {
        Idle,
        Warning,
        Firing,
        Cooldown
    };

    static constexpr float WarningTime = 0.75f;
    static constexpr float FireTime = 0.45f;
    static constexpr float CooldownTime = 0.65f;

    static constexpr float WarningWidth = 3.f;
    static constexpr float BeamWidth = 32.f;

    Stage stage_ = Stage::Idle;
    float remaining_ = 0.f;
    float lockedX_ = 0.f;
    float topY_ = 0.f;
    float height_ = 0.f;

    void beginWarning(const sf::FloatRect& playerHitbox, float arenaWidth) {
        const float playerX =
            playerHitbox.position.x + playerHitbox.size.x * 0.5f;

        const float halfWidth = BeamWidth * 0.5f;
        lockedX_ = arenaWidth >= BeamWidth
            ? std::clamp(playerX, halfWidth, arenaWidth - halfWidth)
            : arenaWidth * 0.5f;

        stage_ = Stage::Warning;
        remaining_ = WarningTime;
    }

    sf::FloatRect beamBounds(float width) const {
        return {
            {lockedX_ - width * 0.5f, topY_},
            {width, height_}
        };
    }

    void drawStrip(
        sf::RenderTarget& target,
        float width,
        sf::Color color
    ) const {
        const auto box = beamBounds(width);

        sf::RectangleShape strip(box.size);
        strip.setPosition(box.position);
        strip.setFillColor(color);
        target.draw(strip);
    }
};