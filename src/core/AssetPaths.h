// AssetPaths.h - candidate locations for an asset, so the game runs whether it is started
// from the project folder or from x64/Debug (relative paths only).
#pragma once
#include <string>
#include <vector>

inline std::vector<std::string> assetPaths(const std::string& relative) {
    return {"assets/" + relative, "../assets/" + relative, "../../assets/" + relative, "../../../assets/" + relative};
}
