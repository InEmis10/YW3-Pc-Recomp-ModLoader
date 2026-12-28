#ifndef YW3MODLOADER_TOOL_H
    #define YW3MODLOADER_TOOL_H

    //Include
    #include <filesystem>

//Namespace
namespace fs = std::filesystem;

fs::path GetRomPath(const std::filesystem::path &lastGameTxt);

#endif //YW3MODLOADER_TOOL_H