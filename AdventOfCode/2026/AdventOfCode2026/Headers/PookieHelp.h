#pragma once
#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdint>
#include <string>

namespace PookieHelp
{
    // Credit to pookie
    [[nodiscard]] inline std::string ReadFileContents(const std::filesystem::path& path) noexcept {
        std::ifstream file(path, std::ios::ate | std::ios::binary);
        if (!file) return {};
        auto fileSize = file.tellg();
        if (fileSize < 0) return {};
        std::string data(std::string::size_type(fileSize), '\0');
        file.seekg(0);
        if (!file.read(data.data(), std::streamsize(fileSize))) return {};
        return data;
    }

    template<typename Func>
    inline constexpr void tokenize(std::string_view str, std::string_view delim, Func&& func) noexcept {
        std::string_view::size_type pos = 0;
        while (true) {
            std::string_view::size_type found = str.find(delim, pos);
            if (found == std::string_view::npos) {
                func(str.substr(pos));
                break;
            }
            func(str.substr(pos, found - pos));
            pos = found + delim.size();
        }
    }

    [[nodiscard]] inline constexpr std::vector<std::string_view> tokenize(std::string_view str, std::string_view delim) noexcept {
        std::vector<std::string_view> result;
        tokenize(str, delim, [&](std::string_view&& view) { result.emplace_back(std::forward<std::string_view>(view)); });
        return result;
    }

    // Credit to me
    std::vector<std::uint32_t> StringListToIntegerList(const std::vector<std::string_view>& stringList)
    {
        std::vector<std::uint32_t> integerList;
        integerList.reserve(stringList.size());

        for (std::string_view string : stringList)
        {
            integerList.push_back(static_cast<std::uint32_t>(std::stoi(std::string(string))));
        }

        return integerList;
    }
}