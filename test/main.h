#include <galns/galns.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>

#ifdef GALNS_PLATFORM_WINDOWS
#   include <fileapi.h>
#   include <shlwapi.h>

HANDLE __io_handle = INVALID_HANDLE_VALUE;
#elif defined(GALNS_PLATFORM_LINUX)
#   include <fcntl.h>
#   include <unistd.h>
#   include <sys/stat.h>
#   include <errno.h>

int __io_fd = -1;
#else
FILE *__io_file = NULL;
#endif

#define DATA_ALLOC_SIZE 512
#define FLAGS_SIZE sizeof(unsigned int)
#define HASH_SIZE 64
#define HEADER_METADATA_SIZE 1024

int _io_open(const char *filename, GALNS_IO_OPENMODE mode)
{
#ifdef GALNS_PLATFORM_WINDOWS
    if (mode == GALNS_IO_OPENMODE_LOAD && !PathFileExistsA(filename)) return -1;

    int creation_mode = OPEN_EXISTING;
    if (mode == GALNS_IO_OPENMODE_NEW)
    {
        creation_mode = CREATE_ALWAYS;
    }

    int access = GENERIC_READ | GENERIC_WRITE;
    int share_mode = FILE_SHARE_READ;
    int flags_attr = FILE_FLAG_OVERLAPPED | FILE_ATTRIBUTE_NORMAL;

    HANDLE handle_temp = CreateFileA(
        filename,
        access,
        share_mode,
        NULL,
        creation_mode,
        flags_attr,
        NULL
    );
    if (handle_temp == INVALID_HANDLE_VALUE) return -2;

    __io_handle = handle_temp;

    return 0;
#elif defined(GALNS_PLATFORM_LINUX)
    int flags = O_LARGEFILE | O_RDWR;
    mode_t modes = 0;
    if (mode == GALNS_IO_OPENMODE_NEW)
    {
        flags |= O_CREAT;
        modes |= S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
    }
    else // LOAD
    {
        if (access(filename, F_OK) < 0) return -1;
        if (access(filename, R_OK) < 0) return -2;
        if (access(filename, W_OK) < 0) return -3;
    }

    int fd_temp = open64(filename, flags, modes);
    if (fd_temp < 0) return -4;

    __io_fd = fd_temp;

    return 0;
#else
    FILE *temp = NULL;

    if (mode == GALNS_IO_OPENMODE_NEW)
    {
        temp = fopen(filename, "wb");
        if (!temp) return -1;

        fclose(temp);
    }

    temp = fopen(filename, "rb+");
    if (!temp) return -2;

    __io_file = temp;

    return 0;
#endif
}

ssize_t _io_read(off64_t offset, void *dst, size_t size)
{
    printf("--- read offset: %lld\n", offset);
#ifdef GALNS_PLATFORM_WINDOWS
    OVERLAPPED overlapped_info;
    ZeroMemory(&overlapped_info, sizeof(overlapped_info));

    overlapped_info.Offset = offset;
    overlapped_info.OffsetHigh = offset >> (sizeof(DWORD) * CHAR_BIT);

    if (!ReadFile(__io_handle, dst, size, NULL, &overlapped_info))
    {
        DWORD lasterror_code = GetLastError();
        if (lasterror_code != ERROR_IO_PENDING) return -1;

        overlapped_info.hEvent = CreateEventA(NULL, TRUE, TRUE, NULL);
        if (!overlapped_info.hEvent) return -2;

        DWORD waitretval = WaitForSingleObject(overlapped_info.hEvent, INFINITE);
        if (waitretval != WAIT_OBJECT_0)
        {
            CloseHandle(overlapped_info.hEvent);

            return -3;
        }

        CloseHandle(overlapped_info.hEvent);
        overlapped_info.hEvent = NULL;
    }

    DWORD read_size = 0;
    if (!GetOverlappedResult(__io_handle, &overlapped_info, &read_size, TRUE)) return -5;

    return overlapped_info.InternalHigh; // use ULONG_PTR instead
#elif defined(GALNS_PLATFORM_LINUX)
    return pread64(__io_fd, dst, size, offset);
#else
    if (fseek(__io_file, offset, SEEK_SET) < 0) return -1;

    return fread(dst, sizeof(unsigned char), size, __io_file);
#endif
}

ssize_t _io_write(off64_t offset, void *src, size_t size)
{
    printf("--- write offset: %lld\n", offset);
#ifdef GALNS_PLATFORM_WINDOWS
    OVERLAPPED overlapped_info;
    ZeroMemory(&overlapped_info, sizeof(overlapped_info));

    overlapped_info.Offset = offset;
    overlapped_info.OffsetHigh = offset >> (sizeof(DWORD) * CHAR_BIT);

    if (!WriteFile(__io_handle, src, size, NULL, &overlapped_info))
    {
        DWORD lasterror_code = GetLastError();
        if (lasterror_code != ERROR_IO_PENDING) return -1;

        overlapped_info.hEvent = CreateEventA(NULL, TRUE, TRUE, NULL);
        if (!overlapped_info.hEvent) return -2;

        DWORD waitretval = WaitForSingleObject(overlapped_info.hEvent, INFINITE);\
        if (waitretval != WAIT_OBJECT_0)
        {
            CloseHandle(overlapped_info.hEvent);
            return -3;
        }

        CloseHandle(overlapped_info.hEvent);
        overlapped_info.hEvent = NULL;
    }

    DWORD written_size = 0;
    if (!GetOverlappedResult(__io_handle, &overlapped_info, &written_size, TRUE)) return -5;

    return overlapped_info.InternalHigh; // use ULONG_PTR instead
#elif defined(GALNS_PLATFORM_LINUX)
    return pwrite64(__io_fd, src, size, offset);
#else
    if (fseek(__io_file, offset, SEEK_SET) < 0) return -1;

    return fwrite(src, sizeof(unsigned char), size, __io_file);
#endif
}

ssize_t _io_size()
{
#ifdef GALNS_PLATFORM_WINDOWS
    LARGE_INTEGER size;
    if (!GetFileSizeEx(__io_handle, &size)) return -1;

    return size.QuadPart;
#elif defined(GALNS_PLATFORM_LINUX)
    struct stat64 fd_stats;
    if (fstat64(__io_fd, &fd_stats) < 0) return -1;

    return fd_stats.st_size;
#else
    if (fseek(__io_file, 0, SEEK_END) < 0) return -1;

    return ftell(__io_file);
#endif
}

ssize_t _io_set_eof(uint64_t length)
{
#ifdef GALNS_PLATFORM_WINDOWS
    LARGE_INTEGER _length;
    _length.QuadPart = length;

    if (!SetFilePointerEx(__io_handle, _length, NULL, FILE_BEGIN)) return -1;
    if (!SetEndOfFile(__io_handle)) return -2;

    LARGE_INTEGER length_result;
    if (!GetFileSizeEx(__io_handle, &length_result)) return -3;

    return length_result.QuadPart;
#elif defined(GALNS_PLATFORM_LINUX) // need to return file size
    if (ftruncate64(__io_fd, length) < 0) return -1;

    struct stat64 fd_stats;
    if (fstat64(__io_fd, &fd_stats) < 0) return -2;

    return fd_stats.st_size;
#else
    if (fseek(__io_file, length-1, SEEK_SET) < 0) return -1;

    if (fputc(0, __io_file) < 0) return -2;

    return ftell(__io_file);
#endif
}

int _io_close()
{
#ifdef GALNS_PLATFORM_WINDOWS
    if (!CloseHandle(__io_handle)) return -1;

    return 0;
#elif defined(GALNS_PLATFORM_LINUX)
    return close(__io_fd);
#else
    return fclose(__io_file);
#endif
}