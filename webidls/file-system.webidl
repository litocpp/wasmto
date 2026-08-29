[SecureContext, Exposed=(Window,Worker)]
interface StorageManager {
  Promise<FileSystemDirectoryHandle> getDirectory();
};

[SecureContext, Exposed=(Window,Worker)]
interface FileSystemHandle {
  readonly attribute FileSystemHandleKind kind;
  readonly attribute DOMString name;
};

[SecureContext, Exposed=(Window,Worker)]
interface FileSystemFileHandle : FileSystemHandle {
  Promise<File> getFile();
  Promise<FileSystemWritableFileStream> createWritable(optional FileSystemCreateWritableOptions options = {});
};

[SecureContext, Exposed=(DedicatedWorker)]
partial interface FileSystemFileHandle {
  Promise<FileSystemSyncAccessHandle> createSyncAccessHandle();
};

[SecureContext, Exposed=(Window,Worker)]
interface FileSystemDirectoryHandle : FileSystemHandle {
  async iterable<USVString, FileSystemHandle>;
  Promise<FileSystemFileHandle> getFileHandle(USVString name, optional FileSystemGetFileOptions options = {});
  Promise<FileSystemDirectoryHandle> getDirectoryHandle(USVString name, optional FileSystemGetDirectoryOptions options = {});
  Promise<undefined> removeEntry(USVString name, optional FileSystemRemoveOptions options = {});
};

[SecureContext, Exposed=(Window,Worker)]
interface FileSystemWritableFileStream {
  Promise<undefined> write(BufferSource data);
  Promise<undefined> seek(unsigned long long position);
  Promise<undefined> truncate(unsigned long long size);
  Promise<undefined> close();
};

[SecureContext, Exposed=(DedicatedWorker)]
interface FileSystemSyncAccessHandle {
  unsigned long long read(BufferSource buffer, optional FileSystemReadWriteOptions options = {});
  unsigned long long write(BufferSource buffer, optional FileSystemReadWriteOptions options = {});
  unsigned long long getSize();
  undefined truncate(unsigned long long newSize);
  undefined flush();
  undefined close();
};

dictionary FileSystemGetFileOptions {
  boolean create = false;
};

dictionary FileSystemGetDirectoryOptions {
  boolean create = false;
};

dictionary FileSystemRemoveOptions {
  boolean recursive = false;
};

dictionary FileSystemCreateWritableOptions {
  boolean keepExistingData = false;
};

dictionary FileSystemReadWriteOptions {
  unsigned long long at;
};

enum FileSystemHandleKind {
  "file",
  "directory"
};
