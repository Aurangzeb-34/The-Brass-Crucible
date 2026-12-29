#include "image.h"

#include <SDL3_image/SDL_image.h>

#include <array>
#include <filesystem>

namespace {
constexpr int MissingTextureSize = 16;
constexpr int MissingTextureCellSize = MissingTextureSize / 2;

SDL_Texture* CreateMissingTexture(SDL_Renderer* renderer) {
    std::array<Uint8, MissingTextureSize * MissingTextureSize * 4> pixels{};
    for (int y = 0; y < MissingTextureSize; ++y) {
        for (int x = 0; x < MissingTextureSize; ++x) {
            const bool magenta = ((x / MissingTextureCellSize) +
                                  (y / MissingTextureCellSize)) % 2 == 0;
            const std::size_t offset =
                static_cast<std::size_t>((y * MissingTextureSize + x) * 4);
            pixels[offset] = magenta ? 255 : 0;
            pixels[offset + 1] = 0;
            pixels[offset + 2] = magenta ? 255 : 0;
            pixels[offset + 3] = SDL_ALPHA_OPAQUE;
        }
    }

    SDL_Texture* missingTexture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STATIC,
        MissingTextureSize,
        MissingTextureSize
    );
    if (!missingTexture) {
        SDL_Log("Error: Failed to create missing-image texture: %s", SDL_GetError());
        return nullptr;
    }

    if (!SDL_UpdateTexture(
            missingTexture,
            nullptr,
            pixels.data(),
            MissingTextureSize * 4)) {
        SDL_Log("Error: Failed to populate missing-image texture: %s", SDL_GetError());
        SDL_DestroyTexture(missingTexture);
        return nullptr;
    }

    return missingTexture;
}
}

// Load a texture and cache its dimensions on successful construction.
Image::Image(SDL_Renderer* renderer, const std::string& filePath, Uint8 alpha) {
    const std::string embeddedPath =
        std::filesystem::path(filePath).lexically_normal().generic_string();
    const image_detail::EmbeddedAssetView embeddedImage =
        image_detail::FindEmbeddedAsset(embeddedPath);
    if (!embeddedImage.data || embeddedImage.size == 0) {
        SDL_Log("Error: Image '%s' was not found in embedded assets.", embeddedPath.c_str());
    } else {
        SDL_IOStream* imageStream =
            SDL_IOFromConstMem(embeddedImage.data, embeddedImage.size);
        if (!imageStream) {
            SDL_Log("Error: Failed to open embedded image '%s': %s",
                    embeddedPath.c_str(), SDL_GetError());
        } else {
            texture = IMG_LoadTexture_IO(renderer, imageStream, true);
            if (!texture) {
                SDL_Log("Error: Failed to load embedded image '%s': %s",
                        embeddedPath.c_str(), SDL_GetError());
            }
        }
    }

    loaded = texture != nullptr;
    if (!texture) {
        texture = CreateMissingTexture(renderer);
    }

    if (!texture) {
        return;
    }

    // Enable blending for the texture and set its alpha modulation. Log errors if these operations fail.
    if (!SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
        SDL_Log("Error: Failed to enable texture blending for '%s': %s", embeddedPath.c_str(), SDL_GetError());
    }

    // Set the texture's alpha modulation to the specified alpha value. Log an error if this operation fails.
    if (!SDL_SetTextureAlphaMod(texture, alpha)) {
        SDL_Log("Error: Failed to set texture alpha for '%s': %s", embeddedPath.c_str(), SDL_GetError());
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
    return loaded;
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
    // Ignore rendering requests only if neither the image nor fallback could be created.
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
