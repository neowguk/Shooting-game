#include "Bullet.hpp"

Bullet::Bullet(sf::Vector2f position, 
               sf::Vector2f velocity,
               sf::Color color)
    : velocity_(velocity) {
    const float radius = body_.getRadius();

    body_.setOrigin({radius, radius});
    body_.setPosition(position);
    body_.setFillColor(color);
}

void Bullet::update(float dt) {
    body_.move(velocity_ * dt);
}

void Bullet::draw(sf::RenderTarget& target) const {
    target.draw(body_);
}

sf::FloatRect Bullet::bounds() const {
    return body_.getGlobalBounds();
}

bool Bullet::isOutside(sf::Vector2f arenaSize, float margin) const {
    const auto position = body_.getPosition();

    return position.x < -margin ||
           position.y < -margin ||
           position.x > arenaSize.x + margin ||
           position.y > arenaSize.y + margin;
}