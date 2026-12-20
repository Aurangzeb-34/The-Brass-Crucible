#pragma once

#include <SDL3/SDL.h>

#include "image.h"

#include <memory>
#include <vector>

/**
 * @brief Represents the player and the images associated with it.
 */
class Player {
public:
    /**
     * @brief Creates the player and loads its card textures.
     * @param renderer Renderer used to create textures.
     */
    explicit Player(SDL_Renderer* renderer);

    /**
     * @brief Updates the player's state based on keyboard input and elapsed time.
     * @param keys The current state of the keyboard keys.
     * @param dt The elapsed time since the last frame in seconds.
     * @param windowWidth The current width of the game window in pixels.
     * @param windowHeight The current height of the game window in pixels.
     */
    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);

    /**
     * @brief Renders the player's assets to the screen using the provided SDL renderer.
     * @param renderer The SDL renderer to use for rendering.
     */
    void Render(SDL_Renderer* renderer) const;

private:
    /// Cards owned by the player.
    std::vector<std::unique_ptr<Image>> cards;
    /// Current player window width.
    int windowWidth = 1280;
    /// Current player window height.
    int windowHeight = 720;
};
