#include "PlayerController.hpp"
#include "Character.hpp"

#include <SFML/Window/Keyboard.hpp>

#include <cmath>

namespace {
constexpr float MoveStep = 5.f;          // 평소 프레임당 이동량
constexpr float SlowMultiplier = 0.40f; // Shift를 누를 때 이동 배율
}

void PlayerController::update(Character& player, bool focused) {
    if (!focused) {
        player.setMoveVisual({0.f, 0.f});
        return;
    }

    using Key = sf::Keyboard::Key;

    sf::Vector2f direction{0.f, 0.f};

    if (sf::Keyboard::isKeyPressed(Key::Left)) {
        direction.x -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(Key::Right)) {
        direction.x += 1.f;
    }
    if (sf::Keyboard::isKeyPressed(Key::Up)) {
        direction.y -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(Key::Down)) {
        direction.y += 1.f;
    }

    player.setMoveVisual(direction);

    if (direction.x == 0.f && direction.y == 0.f) {
        return;
    }

    // 대각선에서도 상하좌우 이동과 속도가 같도록 보정한다.
    const float length = std::sqrt(
        direction.x * direction.x + direction.y * direction.y
    );
    direction /= length;

    const bool slow =
        sf::Keyboard::isKeyPressed(Key::LShift) ||
        sf::Keyboard::isKeyPressed(Key::RShift);

    const float step = MoveStep * (slow ? SlowMultiplier : 1.f);
    player.move(direction * step);
}