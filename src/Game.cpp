#include "Game.hpp"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <iostream>

namespace {
constexpr float MaxFrameTime = 0.05f;
constexpr float PlayerShotInterval = 0.1f;
constexpr float PlayerHitboxSize = 8.f;

sf::FloatRect playerHitbox(const sf::FloatRect& playerBounds) {
    const auto center =
        playerBounds.position + playerBounds.size * 0.5f;

    const sf::Vector2f size{PlayerHitboxSize, PlayerHitboxSize};
    return sf::FloatRect{center - size * 0.5f, size};
}
}

Game::Game()
    : player_(ui_.center()),
      arenaSize_(ui_.center() * 2.f) {
}

void Game::run() {
    bool wasRPressed = false;

    while (ui_.processEvents()) {
        const float dt =
            std::min(clock_.restart().asSeconds(), MaxFrameTime);

        const bool rPressed =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R);
        const bool rJustPressed = rPressed && !wasRPressed;
        wasRPressed = rPressed;

        if (!gameOver_) {
            update(dt);
        } else if (ui_.hasFocus() && rJustPressed) {
            restart();
        }

        render();
    }
}

void Game::restart() {
    player_ = Character(ui_.center());
    controller_ = PlayerController{};

    stage_.reset();

    bulletField_.reset();
    playerBullets_.reset();
    playerShotCooldown_ = 0.f;

    score_.reset();
    gameOver_ = false;
}

void Game::update(float dt) {
    const bool focused = ui_.hasFocus();
    controller_.update(player_, focused);
    player_.keepInside(arenaSize_);

    const auto playerBounds = player_.bounds();
    const auto playerCenter =
        playerBounds.position + playerBounds.size * 0.5f;
    const auto hitbox = playerHitbox(playerBounds);

    const bool firing =
        focused && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z);

    if (!firing) {
        playerShotCooldown_ = 0.f;
    } else {
        if (playerShotCooldown_ > 0.f) {
            playerShotCooldown_ -= dt;
        }

        if (playerShotCooldown_ <= 0.f) {
            playerBullets_.fireUp(playerCenter);
            playerShotCooldown_ += PlayerShotInterval;
        }
    }

    // Z를 떼어도 이미 발사한 탄은 계속 이동한다.
    playerBullets_.move(dt);

    if (const char* reason = stage_.update(
            dt,
            StageContext{
                arenaSize_, playerCenter, playerBounds, hitbox,
                bulletField_, playerBullets_})) {
        endGame(reason);
        return;
    }

    bulletField_.move(dt);

    if (bulletField_.hits(hitbox)) {
        endGame("Bullet hit");
        return;
    }

    score_.update(dt);
    bulletField_.removeOutside(arenaSize_);
    playerBullets_.removeOutside(arenaSize_);
}

void Game::endGame(const char* reason) {
    gameOver_ = true;
    highScore_.submit(score_.points());
    std::cout << "GAME OVER: " << reason << '\n';
}

void Game::render() {

    ui_.clear();
    auto& target = ui_.target();

    stage_.drawBehind(target);
    player_.draw(target);
    stage_.drawFront(target);

    bulletField_.draw(target);

    bulletField_.draw(target);
    playerBullets_.drawPlayerShots(target);

    const auto hitbox = playerHitbox(player_.bounds());

    sf::RectangleShape hitboxMarker(hitbox.size);
    hitboxMarker.setPosition(hitbox.position);
    hitboxMarker.setFillColor(sf::Color{255, 230, 60});
    target.draw(hitboxMarker);

    if (gameOver_) {
        gameOverScreen_.draw(target, arenaSize_);
    }

    score_.draw(target, highScore_.best());
    ui_.display();
}