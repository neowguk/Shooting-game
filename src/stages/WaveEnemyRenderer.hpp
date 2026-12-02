#pragma once

#include "stages/Wave.hpp"
#include "enemy/parts/Look.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include <algorithm>

namespace WaveEnemyRenderer {

inline void draw(sf::RenderTarget& target, const Wave& wave) {
    const auto& spec = wave.spec();
    const sf::Texture* tex = look::texture(spec.look.imagePath);

    sf::CircleShape fallback(spec.hitRadius);
    fallback.setOrigin({spec.hitRadius, spec.hitRadius});
    fallback.setFillColor(sf::Color{170, 80, 255});

    for (const auto& enemy : wave.enemies()) {
        if (!enemy.alive || !enemy.visible) {
            continue;
        }

        if (tex) {
            const auto size = tex->getSize();
            const float w = static_cast<float>(size.x);
            const float h = static_cast<float>(size.y);
            const float scale = spec.look.size / std::max(w, h);

            sf::Sprite sprite(*tex);
            sprite.setOrigin({w * 0.5f, h * 0.5f});
            sprite.setPosition(enemy.position);
            sprite.setScale({scale, scale});
            target.draw(sprite);
        } else {
            fallback.setPosition(enemy.position);
            target.draw(fallback);
        }
    }
}

}