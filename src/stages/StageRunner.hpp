#pragma once

#include "bullets/BulletField.hpp"
#include "enemy/boss/Boss.hpp"
#include "stages/Wave.hpp"
#include "stages/WaveEnemyRenderer.hpp"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>

#include <optional>
#include <utility>

struct StageContext {
    sf::Vector2f arenaSize;
    sf::Vector2f playerCenter;
    sf::FloatRect playerBounds;
    sf::FloatRect playerHitbox;
    BulletField& enemyBullets;
    BulletField& playerBullets;
};

class StageRunner {
public:
    explicit StageRunner(Wave wave) : wave_(std::move(wave)) {}

    void reset() {
        wave_.reset();
        boss_.reset();
    }

    // 플레이어가 죽었다면 사유를, 아니면 nullptr을 돌려준다.
    const char* update(float dt, const StageContext& ctx) {
        return boss_ ? updateBoss(dt, ctx) : updateWave(dt, ctx);
    }

    // 플레이어보다 뒤에 그릴 것 (보스 레이저)
    void drawBehind(sf::RenderTarget& target) {
        if (boss_) {
            boss_->drawLaser(target);
        }
    }

    // 플레이어보다 앞에 그릴 것 (웨이브 적 또는 보스)
    void drawFront(sf::RenderTarget& target) {
        if (boss_) {
            boss_->draw(target);
        } else {
            WaveEnemyRenderer::draw(target, wave_);
        }
    }

private:
    static sf::Vector2f bossStart(sf::Vector2f size) {
        return {size.x * 0.50f, size.y * 0.25f};
    }

    const char* updateWave(float dt, const StageContext& ctx) {
        wave_.takeHits([&](const sf::FloatRect& area) {
            return ctx.playerBullets.consumeHits(area);
        });

        if (wave_.touches(ctx.playerBounds)) {
            return "Enemy contact";
        }

        wave_.update(
            dt,
            ctx.arenaSize,
            [&](const ShotFn& shoot, sf::Vector2f origin) {
                shoot(ctx.enemyBullets, origin, ctx.playerCenter);
            }
        );

        if (wave_.finished()) {
            ctx.enemyBullets.reset();
            boss_.emplace(bossStart(ctx.arenaSize));
        }
        return nullptr;
    }

    const char* updateBoss(float dt, const StageContext& ctx) {
        if (!boss_->isAlive()) {
            return nullptr;
        }

        boss_->takeHits(ctx.playerBullets.consumeHits(boss_->bounds()));
        if (!boss_->isAlive()) {
            return nullptr;
        }

        if (ctx.playerBounds.findIntersection(boss_->bounds())) {
            return "Boss contact";
        }

        boss_->fireIfReady(dt, ctx.enemyBullets);

        if (boss_->updateLaser(dt, ctx.playerHitbox, ctx.arenaSize)) {
            return "Boss laser hit";
        }
        return nullptr;
    }

    Wave wave_;
    std::optional<Boss> boss_;
};