#pragma once

#include <SDL3/SDL.h>

#include "image.h"

#include <memory>
#include <string>
#include <vector>

// Represents the player and the images associated with it.
class Player {
public:
    // Creates a player with no placed images.
    Player();

    // Updates player state using keyboard input and elapsed frame time.
    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    // Renders all images placed for this player.
    void Render(SDL_Renderer* renderer) const;

    // Loads an image and adds it at a position with an explicit size.
    int AddImage(SDL_Renderer* renderer, const std::string& filePath,
                 float x, float y, float width, float height);
    // Loads an image and adds it at a position using its natural size.
    int AddImage(SDL_Renderer* renderer, const std::string& filePath,
                 float x, float y);
    // Moves a placed image to a new position.
    void SetImagePosition(int imageId, float x, float y);
    // Changes the width and height of a placed image.
    void SetImageSize(int imageId, float width, float height);
    // Removes a placed image by its assigned image ID.
    void RemoveImage(int imageId);
    // Removes every placed image owned by the player.
    void ClearImages();

private:
    // Stores an image texture together with its placement and display size.
    struct PlacedImage {
        std::unique_ptr<Image> image;
        float x = 0.0f;
        float y = 0.0f;
        float width = 0.0f;
        float height = 0.0f;
    };

    // Images remain ordered and are destroyed automatically when removed.
    std::vector<std::unique_ptr<PlacedImage>> images;
};
