#include <iostream>

#include "player.h"

namespace {
constexpr int CardCount = 5;
constexpr float CardSize = 128.0f;
constexpr float CardSpacing = 16.0f;
constexpr float BottomMargin = 20.0f;
}

Player::Player(SDL_Renderer* renderer) {
    cards.reserve(CardCount);
    for (int i = 0; i < CardCount; ++i) {
        cards.push_back(std::make_unique<Image>(
            renderer,
            "Assets/Art/Cards/Test_Card.png"
        ));
    }
}

void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {
    /*
    std::cout << "Player::Update called with dt: " << dt
              << ", windowWidth: " << windowWidth
              << ", windowHeight: " << windowHeight
              << ", Frame Rate: " << 1/dt << std::endl;*/
    
    this->windowWidth = windowWidth;
    this->windowHeight = windowHeight;
}

void Player::Render(SDL_Renderer* renderer) const {
    const float totalWidth = (CardCount * CardSize) + ((CardCount - 1) * CardSpacing);
    float x = (static_cast<float>(windowWidth) - totalWidth) / 2.0f;
    float y = static_cast<float>(windowHeight) - CardSize - BottomMargin;

    for (const auto& card : cards) {
        card->Render(renderer, x, y, CardSize, CardSize);
        x += CardSize + CardSpacing;
    }
}
