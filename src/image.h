#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <string>

/** @brief Width and height of an image in pixels. */
struct dimensions {
    float width;  ///< Image width in pixels.
    float height; ///< Image height in pixels.
};

namespace image_detail {
struct EmbeddedAssetView {
    const unsigned char* data;
    std::size_t size;
};

EmbeddedAssetView FindEmbeddedAsset(const std::string& path);
}

/** @brief Owns an SDL texture loaded from the executable's embedded assets. */
class Image {
public:
    /**
     * @brief Loads an embedded texture through the provided SDL renderer.
     * @param renderer Renderer used to create the texture.
     * @param filePath Asset path, such as "Assets/Art/Cards/Test_Card.png".
     * @param alpha Texture alpha from 0 (fully transparent) to 255 (fully opaque).
     */
    Image(SDL_Renderer* renderer, const std::string& filePath, Uint8 alpha = SDL_ALPHA_OPAQUE);

    /** @brief Releases the SDL texture owned by this object. */
    ~Image();

    /** @brief Deleted copy constructor; Image instances are non-copyable. */
    Image(const Image&) = delete;

    /**
     * @brief Deleted copy assignment operator; Image instances are non-copyable.
     * @return Reference to this image.
     */
    Image& operator=(const Image&) = delete;

    /**
     * @brief Reports whether the image texture loaded successfully.
     * @return true if the texture is loaded; false otherwise.
     */
    bool IsLoaded() const;

    /**
     * @brief Returns the texture width in pixels.
     * @return Texture width.
     */
    float Width() const;

    /**
     * @brief Returns the texture height in pixels.
     * @return Texture height.
     */
    float Height() const;

    /**
     * @brief Returns the texture dimensions in pixels.
     * @return Texture width and height in a dimensions struct.
     */
    dimensions Dimensions() const;

    /**
     * @brief Renders at the texture's natural size.
     * @param renderer Renderer used to draw the texture.
     * @param x Destination X position.
     * @param y Destination Y position.
     */
    void Render(SDL_Renderer* renderer, float x, float y) const;
    
    /**
     * @brief Renders at an explicit destination width and height.
     * @param renderer Renderer used to draw the texture.
     * @param x Destination X position.
     * @param y Destination Y position.
     * @param width Destination width.
     * @param height Destination height.
     */
    void Render(SDL_Renderer* renderer, float x, float y, float width, float height) const;

private:
    /// The loaded or fallback SDL texture.
    SDL_Texture* texture = nullptr;
    /// Whether the requested image file loaded successfully.
    bool loaded = false;
    /// Cached texture width reported by SDL.
    float width = 0.0f;
    /// Cached texture height reported by SDL.
    float height = 0.0f;
};
