file(GLOB_RECURSE assets LIST_DIRECTORIES false "${ASSETS_ROOT}/*")

set(source [=[
#include "embedded_assets.h"

#include <string_view>
#include <vector>

namespace {
unsigned char HexDigit(char value) {
    if (value >= '0' && value <= '9') {
        return static_cast<unsigned char>(value - '0');
    }
    return static_cast<unsigned char>(value - 'A' + 10);
}

std::vector<unsigned char> DecodeHex(std::string_view hex) {
    std::vector<unsigned char> bytes;
    bytes.reserve(hex.size() / 2);
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        bytes.push_back(static_cast<unsigned char>(
            (HexDigit(hex[i]) << 4) | HexDigit(hex[i + 1])
        ));
    }
    return bytes;
}

]=])

set(asset_records "")
set(asset_index 0)
foreach(asset IN LISTS assets)
    file(RELATIVE_PATH asset_path "${ASSETS_ROOT}" "${asset}")
    file(TO_CMAKE_PATH "${asset_path}" asset_path)
    set(asset_path "Assets/${asset_path}")
    string(REPLACE "\\" "\\\\" asset_path "${asset_path}")
    string(REPLACE "\"" "\\\"" asset_path "${asset_path}")

    file(READ "${asset}" asset_hex HEX)
    string(LENGTH "${asset_hex}" asset_hex_length)

    string(APPEND source "constexpr char asset_${asset_index}_hex[] =\n")
    if(asset_hex_length EQUAL 0)
        string(APPEND source "    \"\"\n")
    endif()
    set(hex_offset 0)
    while(hex_offset LESS asset_hex_length)
        math(EXPR remaining "${asset_hex_length} - ${hex_offset}")
        if(remaining GREATER 8192)
            set(chunk_length 8192)
        else()
            set(chunk_length "${remaining}")
        endif()
        string(SUBSTRING "${asset_hex}" ${hex_offset} ${chunk_length} hex_chunk)
        string(APPEND source "    \"${hex_chunk}\"\n")
        math(EXPR hex_offset "${hex_offset} + ${chunk_length}")
    endwhile()
    string(APPEND source "    ;\n")

    string(APPEND source
        "std::span<const unsigned char> DecodeAsset${asset_index}() {\n"
        "    static const std::vector<unsigned char> bytes = DecodeHex(asset_${asset_index}_hex);\n"
        "    return {bytes.data(), bytes.size()};\n"
        "}\n\n"
    )
    string(APPEND asset_records
        "    {\"${asset_path}\", DecodeAsset${asset_index}},\n"
    )
    math(EXPR asset_index "${asset_index} + 1")
endforeach()

string(APPEND source
    "struct AssetRecord {\n"
    "    std::string_view path;\n"
    "    std::span<const unsigned char> (*decode)();\n"
    "};\n\n"
    "constexpr AssetRecord assets[] = {\n"
    "${asset_records}"
    "};\n"
    "}\n\n"
    "std::span<const unsigned char> FindEmbeddedAsset(std::string_view path) {\n"
    "    for (const auto& asset : assets) {\n"
    "        if (asset.path == path) {\n"
    "            return asset.decode();\n"
    "        }\n"
    "    }\n"
    "    return {};\n"
    "}\n"
)
file(WRITE "${OUTPUT_CPP}" "${source}")

file(WRITE "${OUTPUT_H}" [=[
#pragma once

#include <span>
#include <string_view>

std::span<const unsigned char> FindEmbeddedAsset(std::string_view path);
]=])
