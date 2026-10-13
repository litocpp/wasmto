// clang-format off
export module wasmto.web:webidl;
import rstd.core;
using namespace rstd::literals;
export namespace wasmto::web::webidl {
inline constexpr auto source="https://fs.spec.whatwg.org/"_str;
struct Operation{rstd::ref<rstd::str> owner,name,result,exposure;};
inline constexpr auto interfaces=rstd::array<rstd::ref<rstd::str>,6>{
"StorageManager"_str,
"FileSystemHandle"_str,
"FileSystemFileHandle"_str,
"FileSystemDirectoryHandle"_str,
"FileSystemWritableFileStream"_str,
"FileSystemSyncAccessHandle"_str,
};
inline constexpr auto dictionaries=rstd::array<rstd::ref<rstd::str>,5>{
"FileSystemGetFileOptions"_str,
"FileSystemGetDirectoryOptions"_str,
"FileSystemRemoveOptions"_str,
"FileSystemCreateWritableOptions"_str,
"FileSystemReadWriteOptions"_str,
};
inline constexpr auto enumerations=rstd::array<rstd::ref<rstd::str>,1>{
"FileSystemHandleKind"_str,
};
inline constexpr auto dedicated_worker_interfaces=rstd::array<rstd::ref<rstd::str>,2>{
"FileSystemFileHandle"_str,
"FileSystemSyncAccessHandle"_str,
};
inline constexpr auto operations=rstd::array<Operation,17>{
Operation{"StorageManager"_str,"getDirectory"_str,"Promise<FileSystemDirectoryHandle>"_str,"Window,Worker"_str},
Operation{"FileSystemFileHandle"_str,"getFile"_str,"Promise<File>"_str,"Window,Worker"_str},
Operation{"FileSystemFileHandle"_str,"createWritable"_str,"Promise<FileSystemWritableFileStream>"_str,"Window,Worker"_str},
Operation{"FileSystemFileHandle"_str,"createSyncAccessHandle"_str,"Promise<FileSystemSyncAccessHandle>"_str,"DedicatedWorker"_str},
Operation{"FileSystemDirectoryHandle"_str,"getFileHandle"_str,"Promise<FileSystemFileHandle>"_str,"Window,Worker"_str},
Operation{"FileSystemDirectoryHandle"_str,"getDirectoryHandle"_str,"Promise<FileSystemDirectoryHandle>"_str,"Window,Worker"_str},
Operation{"FileSystemDirectoryHandle"_str,"removeEntry"_str,"Promise<undefined>"_str,"Window,Worker"_str},
Operation{"FileSystemWritableFileStream"_str,"write"_str,"Promise<undefined>"_str,"Window,Worker"_str},
Operation{"FileSystemWritableFileStream"_str,"seek"_str,"Promise<undefined>"_str,"Window,Worker"_str},
Operation{"FileSystemWritableFileStream"_str,"truncate"_str,"Promise<undefined>"_str,"Window,Worker"_str},
Operation{"FileSystemWritableFileStream"_str,"close"_str,"Promise<undefined>"_str,"Window,Worker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"read"_str,"unsigned long long"_str,"DedicatedWorker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"write"_str,"unsigned long long"_str,"DedicatedWorker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"getSize"_str,"unsigned long long"_str,"DedicatedWorker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"truncate"_str,"undefined"_str,"DedicatedWorker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"flush"_str,"undefined"_str,"DedicatedWorker"_str},
Operation{"FileSystemSyncAccessHandle"_str,"close"_str,"undefined"_str,"DedicatedWorker"_str},
};
}
// clang-format on
