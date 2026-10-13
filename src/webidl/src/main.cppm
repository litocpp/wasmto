module;

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <string_view>

export module wasmto.webidl;

import wasmto.webidl.core;

namespace
{

auto read_text(const std::filesystem::path& path) -> std::optional<std::string> {
    auto input = std::ifstream(path, std::ios::binary | std::ios::ate);
    if (! input) return std::nullopt;
    auto end = input.tellg();
    if (end < 0) return std::nullopt;
    auto output = std::string(static_cast<std::size_t>(end), '\0');
    input.seekg(0);
    if (! output.empty()) input.read(output.data(), static_cast<std::streamsize>(output.size()));
    if (! input) return std::nullopt;
    return output;
}

auto write_text(const std::filesystem::path& path, std::string_view value) -> bool {
    auto output = std::ofstream(path, std::ios::binary | std::ios::trunc);
    output.write(value.data(), static_cast<std::streamsize>(value.size()));
    return static_cast<bool>(output);
}

auto usage() -> int {
    std::fprintf(stderr,
                 "usage: wasmto-webidl <generate|check> <input.webidl> "
                 "<filesystem.cppm> <webidl.cppm>\n");
    return 2;
}

} // namespace

auto main(int argc, char** argv) -> int {
    if (argc != 5) return usage();
    auto source = read_text(argv[2]);
    if (! source) {
        std::fprintf(stderr, "wasmto-webidl: cannot read input\n");
        return 1;
    }
    auto document = wasmto::webidl::parse(*source);
    if (! document) {
        std::fprintf(stderr,
                     "wasmto-webidl: input:%zu: %s\n",
                     document.error().offset,
                     document.error().message.c_str());
        return 1;
    }
    auto generated = wasmto::webidl::generate(*document);
    if (! generated) {
        std::fprintf(stderr, "wasmto-webidl: %s\n", generated.error().message.c_str());
        return 1;
    }
    auto command = std::string_view(argv[1]);
    if (command == "generate") {
        if (! write_text(argv[3], generated->filesystem) ||
            ! write_text(argv[4], generated->metadata)) {
            std::fprintf(stderr, "wasmto-webidl: cannot write generated source\n");
            return 1;
        }
        return 0;
    }
    if (command == "check") {
        auto filesystem = read_text(argv[3]);
        auto metadata   = read_text(argv[4]);
        if (! filesystem || ! metadata) {
            std::fprintf(stderr, "wasmto-webidl: cannot read checked generated source\n");
            return 1;
        }
        if (*filesystem != generated->filesystem || *metadata != generated->metadata) {
            std::fprintf(stderr, "wasmto-webidl: checked generated source is stale\n");
            return 1;
        }
        return 0;
    }
    return usage();
}
