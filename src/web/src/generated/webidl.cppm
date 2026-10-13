// clang-format off
module;
#include <array>
#include <string_view>
export module wasmto.web:webidl;
export namespace wasmto::web::webidl {
inline constexpr auto source=std::string_view("https://fs.spec.whatwg.org/");
struct Operation{std::string_view owner,name,result,exposure;};
inline constexpr auto interfaces=std::array<std::string_view,6>{
"StorageManager",
"FileSystemHandle",
"FileSystemFileHandle",
"FileSystemDirectoryHandle",
"FileSystemWritableFileStream",
"FileSystemSyncAccessHandle",
};
inline constexpr auto dictionaries=std::array<std::string_view,5>{
"FileSystemGetFileOptions",
"FileSystemGetDirectoryOptions",
"FileSystemRemoveOptions",
"FileSystemCreateWritableOptions",
"FileSystemReadWriteOptions",
};
inline constexpr auto enumerations=std::array<std::string_view,1>{
"FileSystemHandleKind",
};
inline constexpr auto dedicated_worker_interfaces=std::array<std::string_view,2>{
"FileSystemFileHandle",
"FileSystemSyncAccessHandle",
};
inline constexpr auto operations=std::array<Operation,17>{
Operation{"StorageManager","getDirectory","Promise<FileSystemDirectoryHandle>","Window,Worker"},
Operation{"FileSystemFileHandle","getFile","Promise<File>","Window,Worker"},
Operation{"FileSystemFileHandle","createWritable","Promise<FileSystemWritableFileStream>","Window,Worker"},
Operation{"FileSystemFileHandle","createSyncAccessHandle","Promise<FileSystemSyncAccessHandle>","DedicatedWorker"},
Operation{"FileSystemDirectoryHandle","getFileHandle","Promise<FileSystemFileHandle>","Window,Worker"},
Operation{"FileSystemDirectoryHandle","getDirectoryHandle","Promise<FileSystemDirectoryHandle>","Window,Worker"},
Operation{"FileSystemDirectoryHandle","removeEntry","Promise<undefined>","Window,Worker"},
Operation{"FileSystemWritableFileStream","write","Promise<undefined>","Window,Worker"},
Operation{"FileSystemWritableFileStream","seek","Promise<undefined>","Window,Worker"},
Operation{"FileSystemWritableFileStream","truncate","Promise<undefined>","Window,Worker"},
Operation{"FileSystemWritableFileStream","close","Promise<undefined>","Window,Worker"},
Operation{"FileSystemSyncAccessHandle","read","unsigned long long","DedicatedWorker"},
Operation{"FileSystemSyncAccessHandle","write","unsigned long long","DedicatedWorker"},
Operation{"FileSystemSyncAccessHandle","getSize","unsigned long long","DedicatedWorker"},
Operation{"FileSystemSyncAccessHandle","truncate","undefined","DedicatedWorker"},
Operation{"FileSystemSyncAccessHandle","flush","undefined","DedicatedWorker"},
Operation{"FileSystemSyncAccessHandle","close","undefined","DedicatedWorker"},
};
}
// clang-format on
