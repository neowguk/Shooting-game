#pragma once

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <filesystem>
#include <iostream>

enum class ShotPattern {
    Aimed,
    Random,
    Fan
};

struct EnemyConfig {
    int maxHealth;
    float moveSpeed;
    float shotInterval;
    float respawnDelay;
    ShotPattern shotPattern;
    float bodyRadius = 18.f;
};

class Enemy {
public:
    explicit Enemy(sf::Vector2f start, EnemyConfig config)
        : body_(config.bodyRadius),
          config_(config),
          health_(config.maxHealth) {
        const float radius = body_.getRadius();

        body_.setOrigin({radius, radius});
        body_.setPosition(start);
        body_.setFillColor(sf::Color{170, 80, 255});
    }

    void update(float dt, sf::Vector2f playerPosition) {
        if (!isAlive()) {
            return;
        }

        const auto direction = playerPosition - body_.getPosition();
        const float distance = direction.length();

        if (distance > 0.f) {
            const float step = std::min(config_.moveSpeed * dt, distance);
            body_.move((direction / distance) * step);
        }
    }

    void draw(sf::RenderTarget& target, bool drawBody = true) const {
        if (!isAlive()) {
            return;
        }

        if (drawBody) {
            drawSprite(target);
        }

        drawHealthBar(target);
    }

    sf::FloatRect bounds() const {
        return body_.getGlobalBounds();
    }

    bool isAlive() const {
        return health_ > 0;
    }

    void takeHits(int hits) {
        if (!isAlive() || hits <= 0) {
            return;
        }

        health_ = std::max(0, health_ - hits);

        if (!isAlive()) {
            respawnRemaining_ = config_.respawnDelay;
        }
    }

    void updateRespawn(float dt, sf::Vector2f spawnPosition) {
        if (isAlive()) {
            return;
        }

        respawnRemaining_ -= dt;

        if (respawnRemaining_ <= 0.f) {
            body_.setPosition(spawnPosition);
            health_ = config_.maxHealth;
            shotTimer_ = 0.f;
            respawnRemaining_ = 0.f;
        }
    }

    ShotPattern shotPattern() const {
        return config_.shotPattern;
    }

    sf::Vector2f shotOrigin() const {
        return body_.getPosition();
    }

    bool readyToFire(float dt) {
        if (!isAlive()) {
            return false;
        }

        shotTimer_ += dt;

        if (shotTimer_ < config_.shotInterval) {
            return false;
        }

        shotTimer_ -= config_.shotInterval;
        return true;
    }

private:
    static bool loadSpriteTexture(sf::Texture& texture, const char* path) {
        if (!texture.loadFromFile(path)) {
            std::cerr << "Failed to load enemy sprite: "
                      << std::filesystem::absolute(path) << '\n';
            return false;
        }

        texture.setSmooth(false);
        return true;
    }

    static const sf::Texture* spriteTexture(ShotPattern pattern) {
        switch (pattern) {
            case ShotPattern::Aimed: {
                static sf::Texture texture;
                static const bool loaded = loadSpriteTexture(
                    texture, "assets/enemy/enemy_aimed.png"
                );
                return loaded ? &texture : nullptr;
            }

            case ShotPattern::Random: {
                static sf::Texture texture;
                static const bool loaded = loadSpriteTexture(
                    texture, "assets/enemy/enemy_random.png"
                );
                return loaded ? &texture : nullptr;
            }

            case ShotPattern::Fan: {
                static sf::Texture texture;
                static const bool loaded = loadSpriteTexture(
                    texture, "assets/enemy/enemy_fan.png"
                );
                return loaded ? &texture : nullptr;
            }
        }

        return nullptr;
    }

    void drawSprite(sf::RenderTarget& target) const {
        const sf::Texture* texture = spriteTexture(config_.shotPattern);

        if (texture == nullptr) {
            target.draw(body_);
            return;
        }

        const auto imageSize = texture->getSize();
        const float width = static_cast<float>(imageSize.x);
        const float height = static_cast<float>(imageSize.y);
        const float diameter = body_.getRadius() * 2.f;
        const float scale = diameter / width;

        sf::Sprite sprite(*texture);
        sprite.setOrigin({width * 0.5f, height * 0.5f});
        sprite.setPosition(body_.getPosition());
        sprite.setScale({scale, scale});

        target.draw(sprite);
    }

    void drawHealthBar(sf::RenderTarget& target) const {
        constexpr float BarWidth = 40.f;
        constexpr float BarHeight = 5.f;
        constexpr float Gap = 4.f;

        const auto box = bounds();
        const sf::Vector2f barPosition{
            box.position.x + (box.size.x - BarWidth) * 0.5f,
            box.position.y - BarHeight - Gap
        };

        const float healthRatio =
            static_cast<float>(health_) / config_.maxHealth;

        sf::RectangleShape background({BarWidth, BarHeight});
        background.setPosition(barPosition);
        background.setFillColor(sf::Color{55, 55, 55});
        target.draw(background);

        sf::RectangleShape fill({BarWidth * healthRatio, BarHeight});
        fill.setPosition(barPosition);
        fill.setFillColor(sf::Color{70, 220, 100});
        target.draw(fill);
    }

    sf::CircleShape body_;

    EnemyConfig config_;
    int health_;
    float shotTimer_ = 0.f;
    float respawnRemaining_ = 0.f;
};