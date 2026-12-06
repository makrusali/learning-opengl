#include "windows.h"

struct File_Result {
    char *data;
    int   size;
    bool  is_valid;
};

File_Result read_entire_file(const char *filename) {
    File_Result result = {};
    HANDLE f = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        return result;
    }

    DWORD high_part;
    DWORD low_part = GetFileSize(f, &high_part);
    if (low_part == INVALID_FILE_SIZE) {
        return result;
    }

    size_t size = low_part | ((size_t)high_part << 32);
    void *buffer = malloc(size);

    DWORD bytes_readed = 0;
    BOOL ok = ReadFile(f, buffer, size, &bytes_readed, NULL);
    if (!ok || bytes_readed != size) {
        return result;
    }

    result.data = (char*)buffer;
    result.size = bytes_readed;
    result.is_valid = true;

    return result;
}
