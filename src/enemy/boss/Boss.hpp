#pragma once

#include "../Enemy.hpp"
#include "BossPhase1.hpp"
#include "BossPhase2.hpp"

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <variant>

class Boss {
public:
    explicit Boss(sf::Vector2f position)
        : body_(position, makeConfig<BossPhase1>()) {
        hasTexture_ = texture_.loadFromFile(ImagePath);

        if (hasTexture_) {
            texture_.setSmooth(false);
        } else {
            std::cerr << "Failed to load boss sprite: "
                      << std::filesystem::absolute(ImagePath) << '\n';
        }
    }

    void takeHits(int hits) {
        if (!body_.isAlive()) {
            return;
        }

        body_.takeHits(hits);

        // 1페이즈 체력이 0이면 같은 위치에서 2페이즈로 전환한다.
        if (!body_.isAlive() &&
            std::holds_alternative<BossPhase1>(pattern_)) {
            const auto position = body_.shotOrigin();

            pattern_.emplace<BossPhase2>();
            body_ = Enemy(position, makeConfig<BossPhase2>());
        }
    }

    void fireIfReady(float dt, BulletField& bullets) {
        auto* phase = std::get_if<BossPhase1>(&pattern_);

        if (phase && body_.readyToFire(dt)) {
            phase->fire(bullets, body_.shotOrigin());
        }
    }

    bool updateLaser(
        float dt,
        const sf::FloatRect& playerHitbox,
        sf::Vector2f arenaSize
    ) {
        auto* phase = std::get_if<BossPhase2>(&pattern_);

        return isAlive() && phase &&
            phase->updateLaser(dt, body_.shotOrigin(), playerHitbox, arenaSize);
    }

    void drawLaser(sf::RenderTarget& target) const {
        if (!isAlive()) {
            return;
        }

        if (const auto* phase = std::get_if<BossPhase2>(&pattern_)) {
            phase->drawLaser(target);
        }
    }

    bool isAlive() const {
        return body_.isAlive();
    }

    sf::FloatRect bounds() const {
        return body_.bounds();
    }

    void draw(sf::RenderTarget& target) const {
        if (!isAlive()) {
            return;
        }

        if (hasTexture_) {
            drawSprite(target);
        } else {
            drawFallback(target);
        }

        // 외형은 위에서 그렸으므로 여기서는 체력바만 그린다.
        body_.draw(target, false);
    }

private:
    static constexpr const char* ImagePath = "assets/enemy/boss.png";
    static constexpr float BodyRadius = 100.f;

    template <typename Phase>
    static EnemyConfig makeConfig() {
        return {
            Phase::MaxHealth,
            0.f,                 // 이동하지 않는다.
            Phase::ShotInterval,
            0.f,                 // 잡몹처럼 재등장하지 않는다.
            ShotPattern::Aimed,  // 실제 발사는 페이즈 클래스가 담당한다.
            BodyRadius
        };
    }

    void drawSprite(sf::RenderTarget& target) const {
        const auto imageSize = texture_.getSize();
        const float width = static_cast<float>(imageSize.x);
        const float height = static_cast<float>(imageSize.y);

        const auto bodySize = bounds().size;
        const float scale = std::min(
            bodySize.x / width,
            bodySize.y / height
        );

        sf::Sprite sprite(texture_);
        sprite.setOrigin({width * 0.5f, height * 0.5f});
        sprite.setPosition(body_.shotOrigin());
        sprite.setScale({scale, scale});

        target.draw(sprite);
    }

    void drawFallback(sf::RenderTarget& target) const {
        sf::CircleShape circle(BodyRadius);
        circle.setOrigin({BodyRadius, BodyRadius});
        circle.setPosition(body_.shotOrigin());
        circle.setFillColor(sf::Color{170, 80, 255});

        target.draw(circle);
    }

    Enemy body_;
    std::variant<BossPhase1, BossPhase2> pattern_{BossPhase1{}};

    sf::Texture texture_;
    bool hasTexture_ = false;
};