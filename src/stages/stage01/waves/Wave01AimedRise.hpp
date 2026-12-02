#pragma once

#include <SFML/System/Vector2.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

class Wave01AimedRise {
public:
    struct Enemy {
        bool visible = false;
        sf::Vector2f position{};
    };

    void reset() {
        elapsed_ = 0.f;
        finished_ = false;
        enemies_ = {};
    }

    bool finished() const { return finished_; }

    const std::array<Enemy, 8>& enemies() const {
        return enemies_;
    }

    // fire(origin, velocity): 기존 적 탄 시스템에 탄 한 발 추가
    template <class Fire>
    void update(float dt, sf::Vector2f viewSize,
                sf::Vector2f playerCenter, Fire&& fire) {
        if (finished_)
            return;

        const float previousTime = elapsed_;
        elapsed_ += dt;

        const float exitAge = turnStart_ + turnDuration_
            + std::max(0.f, viewSize.x + offscreenMargin_
                             - startX_ - turnDistance_) / straightSpeed_;

        // 왼쪽 그룹의 마지막 적이 퇴장한 뒤 오른쪽 그룹 시작.
        const float lastSpawnOffset = (groupSize_ - 1) * spawnInterval_;
        const float rightGroupStart = lastSpawnOffset + exitAge + groupGap_;

        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            const bool fromRight = i >= groupSize_;
            const float spawnTime = (fromRight ? rightGroupStart : 0.f)
                + static_cast<float>(i % groupSize_) * spawnInterval_;
            const float age = elapsed_ - spawnTime;
            const float previousAge = previousTime - spawnTime;
            auto& enemy = enemies_[i];

            if (age < 0.f)
                continue;

            for (float height : {300.f, 600.f}) {
                const float shotAge = (height - startHeight_) / riseSpeed_;
                if (previousAge < shotAge && age >= shotAge) {
                    const auto origin = positionAt(shotAge, viewSize, fromRight);
                    const auto delta = playerCenter - origin;
                    const float distance = std::hypot(delta.x, delta.y);
                    const auto velocity = distance > 0.001f
                        ? delta * (bulletSpeed_ / distance)
                        : sf::Vector2f{0.f, bulletSpeed_};

                    fire(origin, velocity);
                }
            }

            enemy.position = positionAt(age, viewSize, fromRight);
            enemy.visible = age < exitAge;
        }

        // 오른쪽 그룹의 마지막 적까지 퇴장하면 웨이브 종료.
        finished_ = elapsed_ >= rightGroupStart + lastSpawnOffset + exitAge;
    }

private:
    static sf::Vector2f positionAt(float age, sf::Vector2f viewSize,
                                  bool fromRight) {
        float x = startX_;
        float height = startHeight_ + age * riseSpeed_;

        if (age >= turnStart_) {
            const float turnAge = age - turnStart_;
            const float u = std::min(turnAge / turnDuration_, 1.f);

            x += turnDistance_ * u * u
                + straightSpeed_ * std::max(0.f, turnAge - turnDuration_);
            height = 600.f + 150.f * (2.f * u - u * u);
        }

        return {fromRight ? viewSize.x - x : x, viewSize.y - height};
    }

    static constexpr std::size_t groupSize_ = 4;
    static constexpr float spawnInterval_ = 0.35f;
    static constexpr float groupGap_ = 0.5f;
    static constexpr float startX_ = 80.f;
    static constexpr float startHeight_ = -24.f;
    static constexpr float riseSpeed_ = 300.f;
    static constexpr float bulletSpeed_ = 360.f;
    static constexpr float turnDuration_ = 1.f;
    static constexpr float turnDistance_ = 150.f;
    static constexpr float straightSpeed_ = 300.f;
    static constexpr float offscreenMargin_ = 32.f;
    static constexpr float turnStart_ = (600.f - startHeight_) / riseSpeed_;

    float elapsed_ = 0.f;
    bool finished_ = false;
    std::array<Enemy, 8> enemies_{};
};