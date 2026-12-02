#pragma once

#include "Bullet.hpp"
#include "../enemy/Enemy.hpp"

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

class BulletField {
public:
    // 잡몹의 패턴에 따라 발사한다.
    void fireFrom(
        ShotPattern pattern,
        sf::Vector2f origin,
        sf::Vector2f target
    ) {
        const auto offset = target - origin;
        const float aim = std::atan2(offset.y, offset.x);

        switch (pattern) {
            case ShotPattern::Aimed:
                addShot(origin, aim, AimedSpeed);
                break;

            case ShotPattern::Random:
                fireRandom(origin);
                break;

            case ShotPattern::Fan:
                fireFan(origin, aim);
                break;
        }
    }

    // 플레이어 탄을 위쪽으로 한 발 발사한다.
    void fireUp(sf::Vector2f origin) {
        addShot(origin, -Pi / 2.f, PlayerShotSpeed);
    }
     void fireShot(sf::Vector2f origin, float angle, float speed) {
        addShot(origin, angle, speed);
    }

    // 보스 탄을 팔각형 둘레에 배치한 뒤 바깥쪽으로 발사한다.
    void fireOctagon(
        sf::Vector2f origin,
        float rotation,
        int shotCount = DefaultOctagonShotCount
    ) {
        const auto corners = makeOctagonCorners(rotation);

        for (int i = 0; i < shotCount; ++i) {
            const float edgePosition =
                static_cast<float>(i * OctagonSides) / shotCount;
            const int edgeIndex = static_cast<int>(edgePosition);
            const float progress = edgePosition - edgeIndex;

            const auto from = corners[edgeIndex];
            const auto to = corners[(edgeIndex + 1) % OctagonSides];
            const auto offset = from + (to - from) * progress;
            const float angle = std::atan2(offset.y, offset.x);

            addShot(origin + offset, angle, OctagonSpeed);
        }
    }

    void move(float dt) {
        for (auto& bullet : bullets_) {
            bullet.update(dt);
        }
    }

    // 적중 여부만 확인한다. 탄은 제거하지 않는다.
    bool hits(const sf::FloatRect& targetBounds) const {
        return std::any_of(
            bullets_.begin(),
            bullets_.end(),
            [&targetBounds](const Bullet& bullet) {
                return overlaps(bullet, targetBounds);
            }
        );
    }

    // 적중한 탄을 제거하고, 제거한 개수를 반환한다.
    int consumeHits(const sf::FloatRect& targetBounds) {
        const auto firstHit = std::remove_if(
            bullets_.begin(),
            bullets_.end(),
            [&targetBounds](const Bullet& bullet) {
                return overlaps(bullet, targetBounds);
            }
        );

        const int hitCount = static_cast<int>(bullets_.end() - firstHit);
        bullets_.erase(firstHit, bullets_.end());

        return hitCount;
    }

    void removeOutside(sf::Vector2f arenaSize) {
        const auto firstOutside = std::remove_if(
            bullets_.begin(),
            bullets_.end(),
            [arenaSize](const Bullet& bullet) {
                return bullet.isOutside(arenaSize, DespawnMargin);
            }
        );

        bullets_.erase(firstOutside, bullets_.end());
    }

    // 적·보스 탄은 기존 모양으로 그린다.
    void draw(sf::RenderTarget& target) const {
        for (const auto& bullet : bullets_) {
            bullet.draw(target);
        }
    }

    // 플레이어 탄만 PNG 이미지로 그린다.
    void drawPlayerShots(sf::RenderTarget& target) const {
        if (bullets_.empty()) {
            return;
        }

        static const sf::Texture texture = [] {
            sf::Texture result;

            if (result.loadFromFile(PlayerShotImagePath)) {
                result.setSmooth(true);
            } else {
                std::cerr << "Failed to load player bullet sprite: "
                          << PlayerShotImagePath << '\n';
            }

            return result;
        }();

        const auto size = texture.getSize();

        // 이미지가 없으면 탄이 안 보이지 않도록 기존 모양을 사용한다.
        if (size.x == 0 || size.y == 0) {
            draw(target);
            return;
        }

        const float width = static_cast<float>(size.x);
        const float height = static_cast<float>(size.y);
        const float scale = PlayerShotSpriteHeight / height;

        sf::Sprite sprite(texture);
        sprite.setOrigin({width * 0.5f, height * 0.5f});
        sprite.setScale({scale, scale});

        for (const auto& bullet : bullets_) {
            const auto box = bullet.bounds();
            sprite.setPosition(box.position + box.size * 0.5f);
            target.draw(sprite);
        }
    }

    void reset() {
        bullets_.clear();
    }

private:
    static constexpr float Pi = 3.14159265f;
    static constexpr float DespawnMargin = 60.f;

    // 플레이어 탄 설정
    static constexpr float PlayerShotSpeed = 420.f;
    static constexpr float PlayerShotSpriteHeight = 24.f;
    static constexpr const char* PlayerShotImagePath =
        "assets/player/player_bullet.png";

    // 잡몹 탄 설정
    static constexpr float AimedSpeed = 220.f;
    static constexpr float RandomSpeed = 175.f;
    static constexpr float FanSpeed = 165.f;
    static constexpr int RandomShotCount = 3;
    static constexpr int FanShotCount = 7;

    // 보스 팔각형 탄막의 공통 설정
    static constexpr int OctagonSides = 8;
    static constexpr int DefaultOctagonShotCount = 20;
    static constexpr float OctagonRadius = 34.f;
    static constexpr float OctagonSpeed = 160.f;

    std::vector<Bullet> bullets_;
    std::mt19937 rng_{std::random_device{}()};

    static bool overlaps(
        const Bullet& bullet,
        const sf::FloatRect& targetBounds
    ) {
        return targetBounds.findIntersection(bullet.bounds()).has_value();
    }

    static std::array<sf::Vector2f, OctagonSides> makeOctagonCorners(
        float rotation
    ) {
        std::array<sf::Vector2f, OctagonSides> corners{};

        for (int i = 0; i < OctagonSides; ++i) {
            const float angle = rotation + 2.f * Pi * i / OctagonSides;

            corners[i] = {
                std::cos(angle) * OctagonRadius,
                std::sin(angle) * OctagonRadius
            };
        }

        return corners;
    }

    void fireRandom(sf::Vector2f origin) {
        std::uniform_real_distribution<float> angle(-Pi, Pi);

        for (int i = 0; i < RandomShotCount; ++i) {
            addShot(origin, angle(rng_), RandomSpeed);
        }
    }

    void fireFan(sf::Vector2f origin, float aim) {
        constexpr float StartAngle = -Pi / 2.f;
        constexpr float AngleStep = Pi / (FanShotCount - 1);

        for (int i = 0; i < FanShotCount; ++i) {
            addShot(origin, aim + StartAngle + i * AngleStep, FanSpeed);
        }
    }

    void addShot(sf::Vector2f origin, float angle, float speed) {
        const sf::Vector2f direction{
            std::cos(angle),
            std::sin(angle)
        };

        bullets_.emplace_back(origin, direction * speed);
    }
};