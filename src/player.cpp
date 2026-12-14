#include "player.h"

#include <utility>

// The default constructor leaves the player's image collection empty.
Player::Player() = default;

// Reserved for future player movement and state updates.
void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {}

// Draw each placed image at its stored position and size.
void Player::Render(SDL_Renderer* renderer) const {
    for (const auto& placedImage : images) {
        placedImage->image->Render(
            renderer,
            placedImage->x,
            placedImage->y,
            placedImage->width,
            placedImage->height
        );
    }
}

// Load and add an image with caller-specified placement and dimensions.
int Player::AddImage(SDL_Renderer* renderer, const std::string& filePath,
                     float x, float y, float width, float height) {
    // Allocate placement data and load the texture before storing it.
    auto placedImage = std::make_unique<PlacedImage>();
    placedImage->image = std::make_unique<Image>(renderer, filePath);
    placedImage->x = x;
    placedImage->y = y;
    placedImage->width = width;
    placedImage->height = height;

    // A failed load does not consume an image ID or remain in the collection.
    if (!placedImage->image->IsLoaded()) {
        return -1;
    }

    // The vector index becomes the stable identifier for this session.
    const int imageId = static_cast<int>(images.size());
    images.push_back(std::move(placedImage));
    return imageId;
}

// Load and add an image using its natural dimensions.
int Player::AddImage(SDL_Renderer* renderer, const std::string& filePath,
                     float x, float y) {
    // Allocate placement data and load the texture before reading its size.
    auto placedImage = std::make_unique<PlacedImage>();
    placedImage->image = std::make_unique<Image>(renderer, filePath);
    placedImage->x = x;
    placedImage->y = y;
    placedImage->width = placedImage->image->Width();
    placedImage->height = placedImage->image->Height();

    // Reject unloaded textures instead of adding invalid rendering data.
    if (!placedImage->image->IsLoaded()) {
        return -1;
    }

    // Assign the next vector index as the image ID.
    const int imageId = static_cast<int>(images.size());
    images.push_back(std::move(placedImage));
    return imageId;
}

// Move an existing placed image if the supplied ID is valid.
void Player::SetImagePosition(int imageId, float x, float y) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images[imageId]->x = x;
        images[imageId]->y = y;
    }
}

// Resize an existing placed image if the supplied ID is valid.
void Player::SetImageSize(int imageId, float width, float height) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images[imageId]->width = width;
        images[imageId]->height = height;
    }
}

// Remove an image while preserving the relative order of later images.
void Player::RemoveImage(int imageId) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images.erase(images.begin() + imageId);
    }
}

// Release all currently placed images and reset the collection.
void Player::ClearImages() {
    images.clear();
}