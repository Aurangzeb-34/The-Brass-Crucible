#pragma once

#include <SDL3/SDL.h>

#include <string>

struct dimensions {
    float width;
    float height;
};

// Owns an SDL texture loaded from an image file.
class Image {
public:
    // Loads a texture through the provided SDL renderer.
    Image(SDL_Renderer* renderer, const std::string& filePath);
    // Releases the SDL texture owned by this object.
    ~Image();

    // Keep this resource-owning type non-copyable.
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;

    // Reports whether the image texture loaded successfully.
    bool IsLoaded() const;
    // Returns the texture width in pixels.
    float Width() const;
    // Returns the texture height in pixels.
    float Height() const;
    // Return the texture dimensions in pixels.
    dimensions Dimensions() const;
    // Renders at the texture's natural size.
    void Render(SDL_Renderer* renderer, float x, float y) const;
    // Renders at an explicit destination width and height.
    void Render(SDL_Renderer* renderer, float x, float y, float width, float height) const;

private:
    // The SDL texture; a null pointer indicates an unsuccessful load.
    SDL_Texture* texture = nullptr;
    // Cached dimensions reported by SDL for this texture.
    float width = 0.0f;
    float height = 0.0f;
};
