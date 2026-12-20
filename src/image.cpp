#include "image.h"

#include <SDL3_image/SDL_image.h>

// Load a texture and cache its dimensions on successful construction.
Image::Image(SDL_Renderer* renderer, const std::string& filePath) {
    texture = IMG_LoadTexture(renderer, filePath.c_str());
    if (!texture) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Image Load Failed", SDL_GetError(), nullptr);
        SDL_Log("Failed to load image '%s': %s", filePath.c_str(), SDL_GetError());
        return;
    }

    SDL_GetTextureSize(texture, &width, &height);
}

// Destroy the owned SDL texture when the image object is released.
Image::~Image() {
    if (texture) {
        SDL_DestroyTexture(texture);
    }
}

// Return whether the texture was created successfully.
bool Image::IsLoaded() const {
    return texture != nullptr;
}

// Return the cached texture dimensions.
float Image::Width() const { return width; }
float Image::Height() const { return height; }
dimensions Image::Dimensions() const { return {width, height}; }

// Render using the texture's original dimensions.
void Image::Render(SDL_Renderer* renderer, float x, float y) const {
    Render(renderer, x, y, width, height);
}

// Render the texture into an SDL floating-point destination rectangle.
void Image::Render(SDL_Renderer* renderer, float x, float y, float width, float height) const {
    // Ignore rendering requests after a failed image load.
    if (!texture) {
        return;
    }

    SDL_FRect destination{
        x,
        y,
        width,
        height
    };
    SDL_RenderTexture(renderer, texture, nullptr, &destination);
}
