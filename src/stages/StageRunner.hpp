#pragma once

#include "bullets/BulletField.hpp"
#include "enemy/boss/Boss.hpp"
#include "stages/Wave.hpp"
#include "stages/WaveEnemyRenderer.hpp"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

// 스테이지 하나의 내용: 웨이브들을 순서대로 하고, 끝나면 보스가 나온다.
struct StageData {
    std::vector<Wave> waves;
};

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
    explicit StageRunner(StageData data) : data_(std::move(data)) {}

    void reset() {
        for (auto& wave : data_.waves) {
            wave.reset();
        }
        waveIndex_ = 0;
        boss_.reset();
    }

    // 플레이어가 죽었다면 사유를, 아니면 nullptr을 돌려준다.
    const char* update(float dt, const StageContext& ctx) {
        if (!boss_ && waveIndex_ >= data_.waves.size()) {
            boss_.emplace(bossStart(ctx.arenaSize));
        }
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
        } else if (waveIndex_ < data_.waves.size()) {
            WaveEnemyRenderer::draw(target, data_.waves[waveIndex_]);
        }
    }

private:
    static sf::Vector2f bossStart(sf::Vector2f size) {
        return {size.x * 0.50f, size.y * 0.25f};
    }

    const char* updateWave(float dt, const StageContext& ctx) {
        Wave& wave = data_.waves[waveIndex_];

        wave.takeHits([&](const sf::FloatRect& area) {
            return ctx.playerBullets.consumeHits(area);
        });

        if (wave.touches(ctx.playerBounds)) {
            return "Enemy contact";
        }

        wave.update(
            dt,
            ctx.arenaSize,
            [&](const ShotFn& shoot, sf::Vector2f origin) {
                shoot(ctx.enemyBullets, origin, ctx.playerCenter);
            }
        );

        if (wave.finished()) {
            ctx.enemyBullets.reset();
            ++waveIndex_;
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

    StageData data_;
    std::size_t waveIndex_ = 0;
    std::optional<Boss> boss_;
};