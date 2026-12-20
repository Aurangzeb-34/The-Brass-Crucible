#include "image.h"

#include <SDL3_image/SDL_image.h>

#include <filesystem>

namespace {
std::string ResolveAssetPath(const std::string& filePath) {
    const std::filesystem::path path(filePath);
    if (path.is_absolute()) {
        return path.string();
    }

    const char* basePath = SDL_GetBasePath();
    if (!basePath) {
        return filePath;
    }

    const std::filesystem::path resolved =
        std::filesystem::path(basePath) / path;
    return resolved.string();
}
}

// Load a texture and cache its dimensions on successful construction.
Image::Image(SDL_Renderer* renderer, const std::string& filePath, Uint8 alpha) {
    const std::string resolvedPath = ResolveAssetPath(filePath);
    // Load the texture from the specified file path using SDL_image.
    texture = IMG_LoadTexture(renderer, resolvedPath.c_str());
    // If the texture failed to load, log an error message and leave the texture pointer as nullptr.
    if (!texture) {
        SDL_Log("Error: Failed to load image '%s': %s", resolvedPath.c_str(), SDL_GetError());
        return;
    }

    // Enable blending for the texture and set its alpha modulation. Log errors if these operations fail.
    if (!SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
        SDL_Log("Error: Failed to enable texture blending for '%s': %s", resolvedPath.c_str(), SDL_GetError());
    }

    // Set the texture's alpha modulation to the specified alpha value. Log an error if this operation fails.
    if (!SDL_SetTextureAlphaMod(texture, alpha)) {
        SDL_Log("Error: Failed to set texture alpha for '%s': %s", resolvedPath.c_str(), SDL_GetError());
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
