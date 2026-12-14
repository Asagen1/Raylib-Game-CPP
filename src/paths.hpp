#pragma once
#include <string>

void InitAssetRoot();
const std::string& AssetRoot();
std::string Asset(const char* relative);
std::string SettingsPath();
