#include "Game.hpp"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <iostream>

namespace {
constexpr float MaxFrameTime = 0.05f;
constexpr float PlayerShotInterval = 0.1f;
constexpr float RespawnY = -30.f;
constexpr int KillsToSpawnBoss = 1;
constexpr float PlayerHitboxSize = 8.f;

sf::Vector2f aimedStart(sf::Vector2f size) {
    return {size.x * 0.20f, size.y * 0.20f};
}

sf::Vector2f randomStart(sf::Vector2f size) {
    return {size.x * 0.80f, size.y * 0.20f};
}

sf::Vector2f fanStart(sf::Vector2f size) {
    return {size.x * 0.50f, size.y * 0.80f};
}

sf::Vector2f bossStart(sf::Vector2f size) {
    return {size.x * 0.50f, size.y * 0.25f};
}

sf::FloatRect playerHitbox(const sf::FloatRect& playerBounds) {
    const auto center =
        playerBounds.position + playerBounds.size * 0.5f;

    const sf::Vector2f size{PlayerHitboxSize, PlayerHitboxSize};

    return sf::FloatRect{center - size * 0.5f, size};
}
}

Game::Game()
    : player_(ui_.center()),
      arenaSize_(ui_.center() * 2.f),
      aimedEnemy_(aimedStart(arenaSize_)),
      randomEnemy_(randomStart(arenaSize_)),
      fanEnemy_(fanStart(arenaSize_)) {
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

    aimedEnemy_ = AimedEnemy(aimedStart(arenaSize_));
    randomEnemy_ = RandomEnemy(randomStart(arenaSize_));
    fanEnemy_ = FanEnemy(fanStart(arenaSize_));

    bulletField_.reset();
    playerBullets_.reset();
    playerShotCooldown_ = 0.f;

    defeatedEnemies_ = 0;
    boss_.reset();

    score_.reset();
    gameOver_ = false;
}

void Game::update(float dt) {
    const bool focused = ui_.hasFocus();
    controller_.update(player_, focused);
    player_.keepInside(arenaSize_);

    const auto playerPosition = player_.position();
    const auto playerBounds = player_.bounds();

    const bool firing =
        focused && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z);

    if (!firing) {
        playerShotCooldown_ = 0.f;
    } else {
        if (playerShotCooldown_ > 0.f) {
            playerShotCooldown_ -= dt;
        }

        if (playerShotCooldown_ <= 0.f) {
            const auto origin =
                playerBounds.position + playerBounds.size * 0.5f;

            playerBullets_.fireUp(origin);
            playerShotCooldown_ += PlayerShotInterval;
        }
    }

    // Z를 떼어도 이미 발사한 탄은 계속 이동한다.
    playerBullets_.move(dt);

    if (boss_) {
        if (boss_->isAlive()) {
            boss_->takeHits(playerBullets_.consumeHits(boss_->bounds()));

            if (boss_->isAlive()) {
                if (playerBounds.findIntersection(boss_->bounds())) {
                    endGame("Boss contact");
                    return;
                }

                boss_->fireIfReady(dt, bulletField_);

                if (boss_->updateLaser(dt, playerHitbox(playerBounds), arenaSize_)) {
                    endGame("Boss laser hit");
                    return;
                }
            }
        }
    } else {
        aimedEnemy_.updateRespawn(
            dt, {aimedStart(arenaSize_).x, RespawnY}
        );
        randomEnemy_.updateRespawn(
            dt, {randomStart(arenaSize_).x, RespawnY}
        );
        fanEnemy_.updateRespawn(
            dt, {fanStart(arenaSize_).x, RespawnY}
        );

        Enemy* const enemies[] = {
            &aimedEnemy_,
            &randomEnemy_,
            &fanEnemy_
        };

        for (Enemy* enemy : enemies) {
            if (!enemy->isAlive()) {
                continue;
            }

            enemy->update(dt, playerPosition);
            enemy->takeHits(playerBullets_.consumeHits(enemy->bounds()));

            if (!enemy->isAlive()) {
                ++defeatedEnemies_;

                if (defeatedEnemies_ == KillsToSpawnBoss) {
                    bulletField_.reset();
                    boss_.emplace(bossStart(arenaSize_));
                    break;
                }

                continue;
            }

            if (playerBounds.findIntersection(enemy->bounds())) {
                endGame("Enemy contact");
                return;
            }

            if (enemy->readyToFire(dt)) {
                bulletField_.fireFrom(
                    enemy->shotPattern(),
                    enemy->shotOrigin(),
                    playerPosition
                );
            }
        }
    }

    bulletField_.move(dt);

    if (bulletField_.hits(playerHitbox(playerBounds))) {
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

    if (boss_) {
        boss_->drawLaser(target);
    }
    
    player_.draw(target);

    if (boss_) {
        boss_->draw(target);
    } else {
        aimedEnemy_.draw(target);
        randomEnemy_.draw(target);
        fanEnemy_.draw(target);
    }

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