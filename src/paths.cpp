#include "paths.hpp"
#include "raylib.h"

static std::string gRoot = "assets";

static bool Exists(const std::string& p)
{
    return DirectoryExists(p.c_str());
}

void InitAssetRoot()
{
    // Prefer the working directory, then the executable's folder and its parents.
    if (Exists("assets")) {
        gRoot = "assets";
        return;
    }
    if (Exists("../assets")) {
        gRoot = "../assets";
        return;
    }

    std::string app = GetApplicationDirectory();
    if (!app.empty() && app.back() != '/' && app.back() != '\\') app += '/';
    const std::string candidates[] = {app + "assets", app + "../assets", app + "../../assets"};
    for (const auto& c : candidates) {
        if (Exists(c)) {
            gRoot = c;
            return;
        }
    }
    gRoot = "assets";
}

const std::string& AssetRoot()
{
    return gRoot;
}

std::string Asset(const char* relative)
{
    return gRoot + "/" + relative;
}

std::string SettingsPath()
{
    return gRoot + "/../settings.cfg";
}
