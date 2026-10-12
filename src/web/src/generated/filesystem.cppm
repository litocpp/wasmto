// clang-format off
module;
#include <rstd/macro.hpp>

export module wasmto.web:filesystem;

import rstd;
import wasmto;

using namespace rstd::prelude;

namespace wasmto::web::abi
{

extern "C" {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
#define WASMTO_WEB_IMPORT(name) [[clang::import_module("wasmto"), clang::import_name(name)]]
#else
#define WASMTO_WEB_IMPORT(name)
#endif
WASMTO_WEB_IMPORT("__wasmto_runtime_storage_manager")
auto storage_manager() noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_storage_get_directory")
auto storage_get_directory(rstd::uint32_t storage) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_handle_kind")
auto handle_kind(rstd::uint32_t handle) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_handle_name")
auto handle_name(rstd::uint32_t handle) noexcept -> rstd::uint64_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_get_directory_handle")
auto directory_get_directory_handle(rstd::uint32_t directory,
                                    rstd::uint32_t pointer,
                                    rstd::uint32_t length,
                                    rstd::uint32_t create) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_get_file_handle")
auto directory_get_file_handle(rstd::uint32_t directory,
                               rstd::uint32_t pointer,
                               rstd::uint32_t length,
                               rstd::uint32_t create) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_remove_entry")
auto directory_remove_entry(rstd::uint32_t directory,
                            rstd::uint32_t pointer,
                            rstd::uint32_t length,
                            rstd::uint32_t recursive) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_entries")
auto directory_entries(rstd::uint32_t directory) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_get_file")
auto file_get_file(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_create_writable")
auto file_create_writable(rstd::uint32_t file, rstd::uint32_t keep_existing_data) noexcept
    -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_create_sync_access_handle")
auto file_create_sync_access_handle(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_write")
auto writable_write(rstd::uint32_t stream,
                    rstd::uint32_t pointer,
                    rstd::uint32_t length) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_seek")
auto writable_seek(rstd::uint32_t stream, double position) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_truncate")
auto writable_truncate(rstd::uint32_t stream, double size) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_close")
auto writable_close(rstd::uint32_t stream) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_array_buffer")
auto file_array_buffer(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_get_size")
auto sync_get_size(rstd::uint32_t handle) noexcept -> double;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_read")
auto sync_read(rstd::uint32_t handle,
               rstd::uint32_t pointer,
               rstd::uint32_t length,
               double         at) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_write")
auto sync_write(rstd::uint32_t handle,
                rstd::uint32_t pointer,
                rstd::uint32_t length,
                double         at) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_truncate")
void sync_truncate(rstd::uint32_t handle, double size) noexcept;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_flush")
void sync_flush(rstd::uint32_t handle) noexcept;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_close")
void sync_close(rstd::uint32_t handle) noexcept;
#undef WASMTO_WEB_IMPORT
}

} // namespace wasmto::web::abi

export namespace wasmto::web
{

enum class FileSystemHandleKind { File, Directory };

struct StorageManagerTag;
struct FileSystemDirectoryHandleTag;
struct FileSystemFileHandleTag;
struct FileSystemWritableFileStreamTag;
struct FileSystemSyncAccessHandleTag;
struct FileTag;
struct ArrayBufferTag;
struct AsyncIteratorTag;

using StorageManager = Handle<StorageManagerTag>;
using File = Handle<FileTag>;
using ArrayBuffer = Handle<ArrayBufferTag>;
using AsyncIterator = Handle<AsyncIteratorTag>;

class FileSystemDirectoryHandle;
class FileSystemFileHandle;
class FileSystemWritableFileStream;
class FileSystemSyncAccessHandle;

class FileSystemGetHandleOptions {
public:
    constexpr auto create(bool value) noexcept -> FileSystemGetHandleOptions& {
        create_ = value;
        return *this;
    }
    constexpr auto creates() const noexcept -> bool { return create_; }

private:
    bool create_ { false };
};

using FileSystemGetFileOptions = FileSystemGetHandleOptions;
using FileSystemGetDirectoryOptions = FileSystemGetHandleOptions;

class FileSystemRemoveOptions {
public:
    constexpr auto recursive(bool value) noexcept -> FileSystemRemoveOptions& {
        recursive_ = value;
        return *this;
    }
    constexpr auto recurses() const noexcept -> bool { return recursive_; }

private:
    bool recursive_ { false };
};

class FileSystemCreateWritableOptions {
public:
    constexpr auto keep_existing_data(bool value) noexcept -> FileSystemCreateWritableOptions& {
        keep_existing_data_ = value;
        return *this;
    }
    constexpr auto keeps_existing_data() const noexcept -> bool { return keep_existing_data_; }

private:
    bool keep_existing_data_ { false };
};

auto string_pointer(ref<str> value) noexcept -> u32 {
    return u32(static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(value.as_bytes().as_raw_ptr())));
}

class FileSystemHandle {
public:
    explicit FileSystemHandle(JsValue value) noexcept: value_(rstd::move(value)) {}
    auto kind() const noexcept -> FileSystemHandleKind {
        return abi::handle_kind(value_.raw().to_primitive()) == 0 ? FileSystemHandleKind::File
                                                                  : FileSystemHandleKind::Directory;
    }
    auto name() const -> String {
        return wasmto::abi::take_utf8(abi::handle_name(value_.raw().to_primitive()));
    }

private:
    JsValue value_;
};

class FileSystemDirectoryHandle {
public:
    explicit FileSystemDirectoryHandle(Handle<FileSystemDirectoryHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemDirectoryHandle {
        return FileSystemDirectoryHandle(Handle<FileSystemDirectoryHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_directory_handle(ref<str> name,
                              const FileSystemGetDirectoryOptions& options = {}) const
        -> Promise<FileSystemDirectoryHandle> {
        return Promise<FileSystemDirectoryHandle>::from_raw(u32(abi::directory_get_directory_handle(
            raw().to_primitive(),
            string_pointer(name).to_primitive(),
            name.len().to_primitive(),
            options.creates() ? 1U : 0U)));
    }
    auto get_file_handle(ref<str> name, const FileSystemGetFileOptions& options = {}) const
        -> Promise<FileSystemFileHandle>;
    auto remove_entry(ref<str> name, const FileSystemRemoveOptions& options = {}) const
        -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(u32(abi::directory_remove_entry(
            raw().to_primitive(),
            string_pointer(name).to_primitive(),
            name.len().to_primitive(),
            options.recurses() ? 1U : 0U)));
    }
    auto entries() const -> AsyncIterator {
        return AsyncIterator::from_raw(u32(abi::directory_entries(raw().to_primitive())));
    }

private:
    Handle<FileSystemDirectoryHandleTag> handle_;
};

class FileSystemFileHandle {
public:
    explicit FileSystemFileHandle(Handle<FileSystemFileHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemFileHandle {
        return FileSystemFileHandle(Handle<FileSystemFileHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_file() const -> Promise<File> {
        return Promise<File>::from_raw(u32(abi::file_get_file(raw().to_primitive())));
    }
    auto create_writable(const FileSystemCreateWritableOptions& options = {}) const
        -> Promise<FileSystemWritableFileStream>;
    auto create_sync_access_handle() const -> Promise<FileSystemSyncAccessHandle>;

private:
    Handle<FileSystemFileHandleTag> handle_;
};

inline auto FileSystemDirectoryHandle::get_file_handle(
    ref<str> name, const FileSystemGetFileOptions& options) const -> Promise<FileSystemFileHandle> {
    return Promise<FileSystemFileHandle>::from_raw(u32(abi::directory_get_file_handle(
        raw().to_primitive(),
        string_pointer(name).to_primitive(),
        name.len().to_primitive(),
        options.creates() ? 1U : 0U)));
}

class FileSystemWritableFileStream {
public:
    explicit FileSystemWritableFileStream(Handle<FileSystemWritableFileStreamTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemWritableFileStream {
        return FileSystemWritableFileStream(
            Handle<FileSystemWritableFileStreamTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto write(slice<byte> bytes) const -> Promise<JsValue> {
        auto pointer = u32(static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(bytes.as_raw_ptr())));
        return Promise<JsValue>::from_raw(u32(abi::writable_write(
            raw().to_primitive(), pointer.to_primitive(), bytes.len().to_primitive())));
    }
    auto seek(double position) const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(
            u32(abi::writable_seek(raw().to_primitive(), position)));
    }
    auto truncate(double size) const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(
            u32(abi::writable_truncate(raw().to_primitive(), size)));
    }
    auto close() const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(u32(abi::writable_close(raw().to_primitive())));
    }

private:
    Handle<FileSystemWritableFileStreamTag> handle_;
};

inline auto FileSystemFileHandle::create_writable(
    const FileSystemCreateWritableOptions& options) const
    -> Promise<FileSystemWritableFileStream> {
    return Promise<FileSystemWritableFileStream>::from_raw(u32(abi::file_create_writable(
        raw().to_primitive(), options.keeps_existing_data() ? 1U : 0U)));
}

class FileSystemSyncAccessHandle {
public:
    explicit FileSystemSyncAccessHandle(Handle<FileSystemSyncAccessHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemSyncAccessHandle {
        return FileSystemSyncAccessHandle(Handle<FileSystemSyncAccessHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_size() const noexcept -> double { return abi::sync_get_size(raw().to_primitive()); }
    auto read(mut_ref<byte[]> output, double at = 0) const noexcept -> usize {
        auto pointer = static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(output.as_raw_ptr()));
        return usize(abi::sync_read(
            raw().to_primitive(), pointer, output.len().to_primitive(), at));
    }
    auto write(slice<byte> input, double at = 0) const noexcept -> usize {
        auto pointer = static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(input.as_raw_ptr()));
        return usize(abi::sync_write(
            raw().to_primitive(), pointer, input.len().to_primitive(), at));
    }
    void truncate(double size) const noexcept { abi::sync_truncate(raw().to_primitive(), size); }
    void flush() const noexcept { abi::sync_flush(raw().to_primitive()); }
    void close() const noexcept { abi::sync_close(raw().to_primitive()); }

private:
    Handle<FileSystemSyncAccessHandleTag> handle_;
};

inline auto FileSystemFileHandle::create_sync_access_handle() const
    -> Promise<FileSystemSyncAccessHandle> {
    return Promise<FileSystemSyncAccessHandle>::from_raw(
        u32(abi::file_create_sync_access_handle(raw().to_primitive())));
}

inline auto storage_manager() -> StorageManager {
    return StorageManager::from_raw(u32(abi::storage_manager()));
}

inline auto get_directory(const StorageManager& storage) -> Promise<FileSystemDirectoryHandle> {
    return Promise<FileSystemDirectoryHandle>::from_raw(
        u32(abi::storage_get_directory(storage.raw().to_primitive())));
}

inline auto array_buffer(const File& file) -> Promise<ArrayBuffer> {
    return Promise<ArrayBuffer>::from_raw(u32(abi::file_array_buffer(file.raw().to_primitive())));
}

} // namespace wasmto::web
// clang-format on
