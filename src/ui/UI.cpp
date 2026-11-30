#include "UI.hpp"

namespace {
constexpr unsigned int WindowWidth = 600;
constexpr unsigned int WindowHeight = 800;
constexpr unsigned int FrameRate = 60;
const sf::Color BackgroundColor{24, 28, 40};
}

UI::UI()
    : window_(sf::VideoMode({WindowWidth, WindowHeight}), "My First Game") {
    window_.setFramerateLimit(FrameRate);
}

bool UI::processEvents() {
    while (const auto event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            return false;
        }
    }

    return window_.isOpen();
}

sf::Vector2f UI::center() const {
    const auto size = window_.getSize();
    return {size.x / 2.f, size.y / 2.f};
}

sf::RenderTarget& UI::target() {
    return window_;
}

void UI::clear() {
    window_.clear(BackgroundColor);
}

void UI::display() {
    window_.display();
}

bool UI::hasFocus() const {
    return window_.hasFocus();
}