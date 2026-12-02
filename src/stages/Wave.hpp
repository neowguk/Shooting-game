#pragma once

#include "enemy/parts/EnemySpec.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

struct WaveLayout {
    std::size_t groupSize = 4;
    int groups = 2;           // 홀수 번째 그룹은 오른쪽에서 등장
    float spawnInterval = 0.35f;
    float groupGap = 0.5f;
};

class Wave {
public:
    struct Enemy {
        bool visible = false;
        sf::Vector2f position{};
        int health = 0;
        bool alive = true;
    };

    Wave(EnemySpec spec, WaveLayout layout)
        : spec_(std::move(spec)), layout_(layout) {
        reset();
    }

    void reset() {
        elapsed_ = 0.f;
        finished_ = false;
        enemies_.assign(
            layout_.groupSize * static_cast<std::size_t>(layout_.groups),
            Enemy{false, {}, spec_.maxHealth, true}
        );
    }

    bool finished() const { return finished_; }
    const std::vector<Enemy>& enemies() const { return enemies_; }
    const EnemySpec& spec() const { return spec_; }

    template <class Fire>
    void update(float dt, sf::Vector2f view, Fire&& fire) {
        if (finished_) return;

        const float previous = elapsed_;
        elapsed_ += dt;

        const float exitAge = spec_.movement.exitAge(view);
        const float lastOffset =
            static_cast<float>(layout_.groupSize - 1) * layout_.spawnInterval;
        const float groupLength = lastOffset + exitAge + layout_.groupGap;

        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            auto& enemy = enemies_[i];
            if (!enemy.alive) continue;

            const std::size_t group = i / layout_.groupSize;
            const bool fromRight = group % 2 == 1;
            const float spawnTime =
                static_cast<float>(group) * groupLength
                + static_cast<float>(i % layout_.groupSize)
                    * layout_.spawnInterval;

            const float age = elapsed_ - spawnTime;
            const float previousAge = previous - spawnTime;
            if (age < 0.f) continue;

            spec_.attack.fireCrossed(
                previousAge, age,
                [&](float shotAge) {
                    fire(spec_.attack.shoot,
                         spec_.movement.positionAt(shotAge, view, fromRight));
                });

            enemy.position = spec_.movement.positionAt(age, view, fromRight);
            enemy.visible = age < exitAge;
        }

        const float total =
            static_cast<float>(layout_.groups - 1) * groupLength
            + lastOffset + exitAge;
        finished_ = elapsed_ >= total || !anyAlive();
    }

    // consume(FloatRect) -> 그 영역에 맞은 탄 수
    template <class Consume>
    void takeHits(Consume&& consume) {
        for (auto& enemy : enemies_) {
            if (!enemy.alive || !enemy.visible) continue;

            const int hits = consume(boundsOf(enemy));
            if (hits <= 0) continue;

            enemy.health -= hits;
            if (enemy.health <= 0) {
                enemy.health = 0;
                enemy.alive = false;
                enemy.visible = false;
            }
        }
    }

    bool touches(const sf::FloatRect& area) const {
        for (const auto& enemy : enemies_) {
            if (enemy.alive && enemy.visible
                && boundsOf(enemy).findIntersection(area).has_value()) {
                return true;
            }
        }
        return false;
    }

private:
    sf::FloatRect boundsOf(const Enemy& enemy) const {
        const float r = spec_.hitRadius;
        return sf::FloatRect{
            {enemy.position.x - r, enemy.position.y - r},
            {r * 2.f, r * 2.f}
        };
    }

    bool anyAlive() const {
        return std::any_of(enemies_.begin(), enemies_.end(),
                           [](const Enemy& e) { return e.alive; });
    }

    EnemySpec spec_;
    WaveLayout layout_;
    std::vector<Enemy> enemies_;
    float elapsed_ = 0.f;
    bool finished_ = false;
};