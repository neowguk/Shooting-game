#pragma once

#include <SFML/Graphics/Texture.hpp>

#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>

struct Look {
    std::string imagePath;   // 예: "assets/enemy/enemy_aimed.png"
    float size = 56.f;       // 이미지의 가장 긴 변 길이(픽셀)
};

namespace look {

// 같은 경로의 이미지는 한 번만 읽고, 이후에는 보관해 둔 것을 쓴다.
// 읽기에 실패하면 nullptr을 반환한다.
inline const sf::Texture* texture(const std::string& path) {
    static std::map<std::string, sf::Texture> cache;
    static std::set<std::string> failed;

    if (failed.count(path)) {
        return nullptr;
    }

    const auto found = cache.find(path);
    if (found != cache.end()) {
        return &found->second;
    }

    sf::Texture tex;
    if (!tex.loadFromFile(path)) {
        std::cerr << "Failed to load enemy image: " << path << '\n';
        failed.insert(path);
        return nullptr;
    }

    return &cache.emplace(path, std::move(tex)).first->second;
}

}