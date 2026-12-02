#pragma once

#include "ui/UI.hpp"
#include "ui/GameOverScreen.hpp"

#include "player/Character.hpp"
#include "player/PlayerController.hpp"

#include "enemy/boss/Boss.hpp"
#include "bullets/BulletField.hpp"
#include "stages/Wave.hpp"
#include "stages/stage01/waves/Stage01Waves.hpp"

#include "score/Score.hpp"
#include "score/HighScore.hpp"

#include <SFML/System/Clock.hpp>

#include <optional>

class Game {
public:
    Game();
    void run();

private:
    void update(float dt);
    void render();
    void restart();
    void endGame(const char* reason);

    UI ui_;
    Character player_;
    PlayerController controller_;

    BulletField bulletField_;
    BulletField playerBullets_;
    float playerShotCooldown_ = 0.f;

    sf::Vector2f arenaSize_;
    Wave firstWave_ = stage01::aimedRise();
    std::optional<Boss> boss_;

    sf::Clock clock_;
    GameOverScreen gameOverScreen_;
    Score score_;
    HighScore highScore_;

    bool gameOver_ = false;
};