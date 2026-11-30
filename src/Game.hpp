#pragma once

#include "ui/UI.hpp"
#include "ui/GameOverScreen.hpp"

#include "player/Character.hpp"
#include "player/PlayerController.hpp"

#include "enemy/AimedEnemy.hpp"
#include "enemy/RandomEnemy.hpp"
#include "enemy/FanEnemy.hpp"

#include "enemy/boss/Boss.hpp"
#include <optional>

#include "bullets/BulletField.hpp"

#include "score/Score.hpp"
#include "score/HighScore.hpp"

#include <SFML/System/Clock.hpp>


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
    AimedEnemy aimedEnemy_;
    RandomEnemy randomEnemy_;
    FanEnemy fanEnemy_;
    int defeatedEnemies_ = 0;
    std::optional<Boss> boss_;
    sf::Clock clock_;
    GameOverScreen gameOverScreen_;
    Score score_;
    HighScore highScore_;

    bool gameOver_ = false;
};