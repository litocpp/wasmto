// clang-format off
module;

#include <array>
#include <string_view>

export module wasm.js.web:webidl;

export namespace wasm_js::web::webidl
{

struct Operation {
    std::string_view owner;
    std::string_view name;
    std::string_view result;
    std::string_view exposure;
};

inline constexpr auto source = std::string_view("https://fs.spec.whatwg.org/");

inline constexpr auto interfaces = std::array {
    std::string_view("StorageManager"),
    std::string_view("FileSystemHandle"),
    std::string_view("FileSystemFileHandle"),
    std::string_view("FileSystemDirectoryHandle"),
    std::string_view("FileSystemWritableFileStream"),
    std::string_view("FileSystemSyncAccessHandle"),
};

inline constexpr auto dictionaries = std::array {
    std::string_view("FileSystemGetFileOptions"),
    std::string_view("FileSystemGetDirectoryOptions"),
    std::string_view("FileSystemRemoveOptions"),
    std::string_view("FileSystemCreateWritableOptions"),
    std::string_view("FileSystemReadWriteOptions"),
};

inline constexpr auto enumerations = std::array {
    std::string_view("FileSystemHandleKind"),
};

inline constexpr auto operations = std::array {
    Operation { "StorageManager", "getDirectory", "Promise<FileSystemDirectoryHandle>", "Window,Worker" },
    Operation { "FileSystemFileHandle", "getFile", "Promise<File>", "Window,Worker" },
    Operation { "FileSystemFileHandle", "createWritable", "Promise<FileSystemWritableFileStream>", "Window,Worker" },
    Operation { "FileSystemFileHandle", "createSyncAccessHandle", "Promise<FileSystemSyncAccessHandle>", "DedicatedWorker" },
    Operation { "FileSystemDirectoryHandle", "getFileHandle", "Promise<FileSystemFileHandle>", "Window,Worker" },
    Operation { "FileSystemDirectoryHandle", "getDirectoryHandle", "Promise<FileSystemDirectoryHandle>", "Window,Worker" },
    Operation { "FileSystemDirectoryHandle", "removeEntry", "Promise<undefined>", "Window,Worker" },
    Operation { "FileSystemWritableFileStream", "write", "Promise<undefined>", "Window,Worker" },
    Operation { "FileSystemWritableFileStream", "seek", "Promise<undefined>", "Window,Worker" },
    Operation { "FileSystemWritableFileStream", "truncate", "Promise<undefined>", "Window,Worker" },
    Operation { "FileSystemWritableFileStream", "close", "Promise<undefined>", "Window,Worker" },
    Operation { "FileSystemSyncAccessHandle", "read", "unsigned long long", "DedicatedWorker" },
    Operation { "FileSystemSyncAccessHandle", "write", "unsigned long long", "DedicatedWorker" },
    Operation { "FileSystemSyncAccessHandle", "getSize", "unsigned long long", "DedicatedWorker" },
    Operation { "FileSystemSyncAccessHandle", "truncate", "undefined", "DedicatedWorker" },
    Operation { "FileSystemSyncAccessHandle", "flush", "undefined", "DedicatedWorker" },
    Operation { "FileSystemSyncAccessHandle", "close", "undefined", "DedicatedWorker" },
};

inline constexpr auto dedicated_worker_interfaces = std::array {
    std::string_view("FileSystemFileHandle"),
    std::string_view("FileSystemSyncAccessHandle"),
};

} // namespace wasm_js::web::webidl
// clang-format on
