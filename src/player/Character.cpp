#include "Character.hpp"

#include <stdexcept>
#include <string>

Character::Character(sf::Vector2f position)
    : body_({48.f, 48.f}) {
    body_.setOrigin(body_.getSize() / 2.f);
    body_.setPosition(position);

    const std::array<const char*, PoseCount> paths = {
        "assets/player/player_idle.png",
        "assets/player/player_up.png",
        "assets/player/player_left.png",
        "assets/player/player_right.png",
        "assets/player/player_down.png"
    };

    for (std::size_t i = 0; i < paths.size(); ++i) {
        if (!textures_[i].loadFromFile(paths[i])) {
            throw std::runtime_error(
                std::string("Failed to load player sprite: ") + paths[i]
            );
        }

        textures_[i].setSmooth(false);
    }
}

void Character::setMoveVisual(sf::Vector2f direction) {
    // 대각선 이동이면 좌우 기울기 자세를 우선한다.
    if (direction.x < 0.f) {
        pose_ = Left;
    } else if (direction.x > 0.f) {
        pose_ = Right;
    } else if (direction.y < 0.f) {
        pose_ = Up;
    } else if (direction.y > 0.f) {
        pose_ = Down;
    } else {
        pose_ = Idle;
    }
}

void Character::draw(sf::RenderTarget& target) const {
    sf::Sprite sprite(textures_[pose_]);

    // 투명 여백과 불꽃 길이가 아니라 기체 본체를 기준으로 배치한다.
    sprite.setOrigin({240.f, 180.f});

    constexpr float scale = 48.f / 330.f;
    sprite.setScale({scale, scale});
    sprite.setPosition(body_.getPosition());

    target.draw(sprite);
}

void Character::move(sf::Vector2f offset) {
    body_.move(offset);
}

void Character::keepInside(sf::Vector2f arenaSize) {
    const auto box = bounds();
    const float right = box.position.x + box.size.x;
    const float bottom = box.position.y + box.size.y;

    sf::Vector2f correction{0.f, 0.f};

    if (box.position.x < 0.f) {
        correction.x = -box.position.x;
    } else if (right > arenaSize.x) {
        correction.x = arenaSize.x - right;
    }

    if (box.position.y < 0.f) {
        correction.y = -box.position.y;
    } else if (bottom > arenaSize.y) {
        correction.y = arenaSize.y - bottom;
    }

    if (correction.x != 0.f || correction.y != 0.f) {
        move(correction);
    }
}

sf::FloatRect Character::bounds() const {
    return body_.getGlobalBounds();
}

sf::Vector2f Character::position() const {
    return body_.getPosition();
}