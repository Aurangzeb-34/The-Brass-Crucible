#pragma once

#include <span>
#include <string_view>

std::span<const unsigned char> FindEmbeddedAsset(std::string_view path);
