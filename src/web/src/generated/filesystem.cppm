// clang-format off
module;
#include <rstd/macro.hpp>

export module wasmto.web:filesystem;
import rstd;
import wasmto;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto::web {
struct AsyncIteratorTag;
using AsyncIterator = wasmto::Handle<AsyncIteratorTag>;
struct FileTag;
using File = wasmto::Handle<FileTag>;
enum class FileSystemHandleKind {File,Directory,};
}
export namespace wasmto {
template<> struct ValueCodec<wasmto::web::FileSystemHandleKind> {
static auto encode(wasmto::web::FileSystemHandleKind value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::FileSystemHandleKind::File:return Ok(JsValue::string("file"_str));
case wasmto::web::FileSystemHandleKind::Directory:return Ok(JsValue::string("directory"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::FileSystemHandleKind,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="file"_str)return Ok(wasmto::web::FileSystemHandleKind::File);
if(text->as_str()=="directory"_str)return Ok(wasmto::web::FileSystemHandleKind::Directory);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
}
export namespace wasmto::web {
inline auto convert_file_system_handle_kind(ref<str> value)->FileSystemHandleKind {return wasmto::decode_js_value<FileSystemHandleKind>(JsValue::string(value)).unwrap();}
class FileSystemCreateWritableOptions;
class FileSystemGetHandleOptions;
class FileSystemRemoveOptions;
using FileSystemGetDirectoryOptions=FileSystemGetHandleOptions;
using FileSystemGetFileOptions=FileSystemGetHandleOptions;
class StorageManager;
struct StorageManagerTag;
class FileSystemHandle;
struct FileSystemHandleTag;
class FileSystemFileHandle;
struct FileSystemFileHandleTag;
class FileSystemDirectoryHandle;
struct FileSystemDirectoryHandleTag;
class FileSystemWritableFileStream;
struct FileSystemWritableFileStreamTag;
class FileSystemSyncAccessHandle;
struct FileSystemSyncAccessHandleTag;
namespace filesystem_abi {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getDirectory"))]]
auto filesystem_storage_manager_get_directory(JsValue receiver)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, getter, js_name("kind"))]]
auto filesystem_file_system_handle_kind(JsValue receiver)->String;
[[pmacro::attr("wasmto::bindgen", import, method, getter, js_name("name"))]]
auto filesystem_file_system_handle_name(JsValue receiver)->String;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getFile"))]]
auto filesystem_file_system_file_handle_get_file(JsValue receiver)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createWritable"))]]
auto filesystem_file_system_file_handle_create_writable(JsValue receiver,JsValue options)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createSyncAccessHandle"))]]
auto filesystem_file_system_file_handle_create_sync_access_handle(JsValue receiver)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getFileHandle"))]]
auto filesystem_file_system_directory_handle_get_file_handle(JsValue receiver,ref<str> name,JsValue options)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getDirectoryHandle"))]]
auto filesystem_file_system_directory_handle_get_directory_handle(JsValue receiver,ref<str> name,JsValue options)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("removeEntry"))]]
auto filesystem_file_system_directory_handle_remove_entry(JsValue receiver,ref<str> name,JsValue options)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("entries"))]]
auto filesystem_file_system_directory_handle_entries(JsValue receiver)->JsValue;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("write"))]]
auto filesystem_file_system_writable_file_stream_write(JsValue receiver,slice<byte> data)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("seek"))]]
auto filesystem_file_system_writable_file_stream_seek(JsValue receiver,double position)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("truncate"))]]
auto filesystem_file_system_writable_file_stream_truncate(JsValue receiver,double size)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("close"))]]
auto filesystem_file_system_writable_file_stream_close(JsValue receiver)->Promise<JsValue>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("read"))]]
auto filesystem_file_system_sync_access_handle_read(JsValue receiver,mut_ref<byte[]> buffer,JsValue at)->u32;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("write"))]]
auto filesystem_file_system_sync_access_handle_write(JsValue receiver,slice<byte> buffer,JsValue at)->u32;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getSize"))]]
auto filesystem_file_system_sync_access_handle_get_size(JsValue receiver)->double;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("truncate"))]]
auto filesystem_file_system_sync_access_handle_truncate(JsValue receiver,double newSize)->void;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("flush"))]]
auto filesystem_file_system_sync_access_handle_flush(JsValue receiver)->void;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("close"))]]
auto filesystem_file_system_sync_access_handle_close(JsValue receiver)->void;
#endif
}
class StorageManager {
public:
explicit StorageManager(JsValue value):value_(rstd::move(value)){}
explicit StorageManager(wasmto::Handle<StorageManagerTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->StorageManager {return StorageManager(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_directory()const->Promise<FileSystemDirectoryHandle>;
private:
JsValue value_;
};
class FileSystemHandle {
public:
explicit FileSystemHandle(JsValue value):value_(rstd::move(value)){}
explicit FileSystemHandle(wasmto::Handle<FileSystemHandleTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->FileSystemHandle {return FileSystemHandle(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto kind()const->FileSystemHandleKind;
auto name()const->String;
private:
JsValue value_;
};
class FileSystemFileHandle {
public:
explicit FileSystemFileHandle(JsValue value):value_(rstd::move(value)){}
explicit FileSystemFileHandle(wasmto::Handle<FileSystemFileHandleTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->FileSystemFileHandle {return FileSystemFileHandle(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_file()const->Promise<File>;
auto create_writable(const FileSystemCreateWritableOptions& options)const->Promise<FileSystemWritableFileStream>;
auto create_sync_access_handle()const->Promise<FileSystemSyncAccessHandle>;
private:
JsValue value_;
};
class FileSystemDirectoryHandle {
public:
explicit FileSystemDirectoryHandle(JsValue value):value_(rstd::move(value)){}
explicit FileSystemDirectoryHandle(wasmto::Handle<FileSystemDirectoryHandleTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->FileSystemDirectoryHandle {return FileSystemDirectoryHandle(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_file_handle(ref<str> name,const FileSystemGetHandleOptions& options)const->Promise<FileSystemFileHandle>;
auto get_directory_handle(ref<str> name,const FileSystemGetHandleOptions& options)const->Promise<FileSystemDirectoryHandle>;
auto remove_entry(ref<str> name,const FileSystemRemoveOptions& options)const->Promise<JsValue>;
auto entries()const->AsyncIterator;
private:
JsValue value_;
};
class FileSystemWritableFileStream {
public:
explicit FileSystemWritableFileStream(JsValue value):value_(rstd::move(value)){}
explicit FileSystemWritableFileStream(wasmto::Handle<FileSystemWritableFileStreamTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->FileSystemWritableFileStream {return FileSystemWritableFileStream(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto write(slice<byte> data)const->Promise<JsValue>;
auto seek(double position)const->Promise<JsValue>;
auto truncate(double size)const->Promise<JsValue>;
auto close()const->Promise<JsValue>;
private:
JsValue value_;
};
class FileSystemSyncAccessHandle {
public:
explicit FileSystemSyncAccessHandle(JsValue value):value_(rstd::move(value)){}
explicit FileSystemSyncAccessHandle(wasmto::Handle<FileSystemSyncAccessHandleTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->FileSystemSyncAccessHandle {return FileSystemSyncAccessHandle(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto read(mut_ref<byte[]> buffer,double at)const->usize;
auto write(slice<byte> buffer,double at)const->usize;
auto get_size()const->double;
auto truncate(double newSize)const->void;
auto flush()const->void;
auto close()const->void;
private:
JsValue value_;
};
class FileSystemCreateWritableOptions {
public:
constexpr auto keep_existing_data(bool value)->FileSystemCreateWritableOptions& {keep_existing_data_=rstd::move(value);return *this;}
constexpr auto keeps_existing_data()const->bool {return keep_existing_data_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
auto encoded_keep_existing_data=wasmto::encode_js_value(keep_existing_data_);
if(encoded_keep_existing_data.is_err())return Err(rstd::move(encoded_keep_existing_data).unwrap_err());
output.set_property("keepExistingData"_str,*encoded_keep_existing_data);
return Ok(rstd::move(output));}
auto to_value()const->JsValue {return try_to_value().unwrap();}
private:
bool keep_existing_data_{false};
};
class FileSystemGetHandleOptions {
public:
constexpr auto create(bool value)->FileSystemGetHandleOptions& {create_=rstd::move(value);return *this;}
constexpr auto creates()const->bool {return create_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
auto encoded_create=wasmto::encode_js_value(create_);
if(encoded_create.is_err())return Err(rstd::move(encoded_create).unwrap_err());
output.set_property("create"_str,*encoded_create);
return Ok(rstd::move(output));}
auto to_value()const->JsValue {return try_to_value().unwrap();}
private:
bool create_{false};
};
class FileSystemRemoveOptions {
public:
constexpr auto recursive(bool value)->FileSystemRemoveOptions& {recursive_=rstd::move(value);return *this;}
constexpr auto recurses()const->bool {return recursive_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
auto encoded_recursive=wasmto::encode_js_value(recursive_);
if(encoded_recursive.is_err())return Err(rstd::move(encoded_recursive).unwrap_err());
output.set_property("recursive"_str,*encoded_recursive);
return Ok(rstd::move(output));}
auto to_value()const->JsValue {return try_to_value().unwrap();}
private:
bool recursive_{false};
};
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
inline auto StorageManager::get_directory()const->Promise<FileSystemDirectoryHandle> {
auto result=filesystem_abi::filesystem_storage_manager_get_directory(value_);
return Promise<FileSystemDirectoryHandle>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemHandle::kind()const->FileSystemHandleKind {
auto result=filesystem_abi::filesystem_file_system_handle_kind(value_);
return convert_file_system_handle_kind(rstd::move(result).as_str());
}
inline auto FileSystemHandle::name()const->String {
auto result=filesystem_abi::filesystem_file_system_handle_name(value_);
return rstd::move(result);
}
inline auto FileSystemFileHandle::get_file()const->Promise<File> {
auto result=filesystem_abi::filesystem_file_system_file_handle_get_file(value_);
return Promise<File>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemFileHandle::create_writable(const FileSystemCreateWritableOptions& options={})const->Promise<FileSystemWritableFileStream> {
auto arg_options=wasmto::encode_js_value(options);if(arg_options.is_err())rstd::panic{"WebIDL value conversion failed"};
auto result=filesystem_abi::filesystem_file_system_file_handle_create_writable(value_,*arg_options);
return Promise<FileSystemWritableFileStream>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemFileHandle::create_sync_access_handle()const->Promise<FileSystemSyncAccessHandle> {
auto result=filesystem_abi::filesystem_file_system_file_handle_create_sync_access_handle(value_);
return Promise<FileSystemSyncAccessHandle>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemDirectoryHandle::get_file_handle(ref<str> name,const FileSystemGetHandleOptions& options={})const->Promise<FileSystemFileHandle> {
auto arg_options=wasmto::encode_js_value(options);if(arg_options.is_err())rstd::panic{"WebIDL value conversion failed"};
auto result=filesystem_abi::filesystem_file_system_directory_handle_get_file_handle(value_,name,*arg_options);
return Promise<FileSystemFileHandle>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemDirectoryHandle::get_directory_handle(ref<str> name,const FileSystemGetHandleOptions& options={})const->Promise<FileSystemDirectoryHandle> {
auto arg_options=wasmto::encode_js_value(options);if(arg_options.is_err())rstd::panic{"WebIDL value conversion failed"};
auto result=filesystem_abi::filesystem_file_system_directory_handle_get_directory_handle(value_,name,*arg_options);
return Promise<FileSystemDirectoryHandle>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemDirectoryHandle::remove_entry(ref<str> name,const FileSystemRemoveOptions& options={})const->Promise<JsValue> {
auto arg_options=wasmto::encode_js_value(options);if(arg_options.is_err())rstd::panic{"WebIDL value conversion failed"};
auto result=filesystem_abi::filesystem_file_system_directory_handle_remove_entry(value_,name,*arg_options);
return Promise<JsValue>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemDirectoryHandle::entries()const->AsyncIterator {
auto result=filesystem_abi::filesystem_file_system_directory_handle_entries(value_);
return wasmto::decode_js_value<AsyncIterator>(rstd::move(result)).unwrap();
}
inline auto FileSystemWritableFileStream::write(slice<byte> data)const->Promise<JsValue> {
auto result=filesystem_abi::filesystem_file_system_writable_file_stream_write(value_,data);
return Promise<JsValue>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemWritableFileStream::seek(double position)const->Promise<JsValue> {
auto result=filesystem_abi::filesystem_file_system_writable_file_stream_seek(value_,position);
return Promise<JsValue>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemWritableFileStream::truncate(double size)const->Promise<JsValue> {
auto result=filesystem_abi::filesystem_file_system_writable_file_stream_truncate(value_,size);
return Promise<JsValue>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemWritableFileStream::close()const->Promise<JsValue> {
auto result=filesystem_abi::filesystem_file_system_writable_file_stream_close(value_);
return Promise<JsValue>::from_raw(rstd::move(result).into_value().into_raw());
}
inline auto FileSystemSyncAccessHandle::read(mut_ref<byte[]> buffer,double at=double(0))const->usize {
auto arg_at=JsValue::object();arg_at.set_property("at"_str,JsValue::number(f64(at)));
auto result=filesystem_abi::filesystem_file_system_sync_access_handle_read(value_,buffer,arg_at);
return usize(rstd::move(result).to_primitive());
}
inline auto FileSystemSyncAccessHandle::write(slice<byte> buffer,double at=double(0))const->usize {
auto arg_at=JsValue::object();arg_at.set_property("at"_str,JsValue::number(f64(at)));
auto result=filesystem_abi::filesystem_file_system_sync_access_handle_write(value_,buffer,arg_at);
return usize(rstd::move(result).to_primitive());
}
inline auto FileSystemSyncAccessHandle::get_size()const->double {
auto result=filesystem_abi::filesystem_file_system_sync_access_handle_get_size(value_);
return rstd::move(result);
}
inline auto FileSystemSyncAccessHandle::truncate(double newSize)const->void {
filesystem_abi::filesystem_file_system_sync_access_handle_truncate(value_,newSize);
}
inline auto FileSystemSyncAccessHandle::flush()const->void {
filesystem_abi::filesystem_file_system_sync_access_handle_flush(value_);
}
inline auto FileSystemSyncAccessHandle::close()const->void {
filesystem_abi::filesystem_file_system_sync_access_handle_close(value_);
}

namespace filesystem_abi {
extern "C" [[clang::import_module("wasmto"),clang::import_name("__wasmto_runtime_storage_manager")]] auto storage_manager()->rstd::uint32_t;
extern "C" [[clang::import_module("wasmto"),clang::import_name("__wasmto_runtime_file_array_buffer")]] auto file_array_buffer(rstd::uint32_t)->rstd::uint32_t;
}
inline auto storage_manager()->StorageManager{return StorageManager::from_raw(u32(filesystem_abi::storage_manager()));}
inline auto get_directory(const StorageManager& storage)->Promise<FileSystemDirectoryHandle>{return storage.get_directory();}
inline auto array_buffer(const File& file)->Promise<ArrayBuffer>{return Promise<ArrayBuffer>::from_raw(u32(filesystem_abi::file_array_buffer(file.raw().to_primitive())));}

#endif
}
export namespace rstd {
template<> struct Impl<wasmto::Abi,::wasmto::web::StorageManager>:wasmto::abi::Handle<::wasmto::web::StorageManager,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::FileSystemHandle>:wasmto::abi::Handle<::wasmto::web::FileSystemHandle,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::FileSystemFileHandle>:wasmto::abi::Handle<::wasmto::web::FileSystemFileHandle,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::FileSystemDirectoryHandle>:wasmto::abi::Handle<::wasmto::web::FileSystemDirectoryHandle,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::FileSystemWritableFileStream>:wasmto::abi::Handle<::wasmto::web::FileSystemWritableFileStream,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::FileSystemSyncAccessHandle>:wasmto::abi::Handle<::wasmto::web::FileSystemSyncAccessHandle,wasmto::abi::Kind::JsValue>{};
}
// clang-format on
