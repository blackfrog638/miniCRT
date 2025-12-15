#include "minicrt.h"

int mini_crt_io_init(){
    return 1;
}

#ifdef WIN32
#include <windows.h>

FILE* fopen(const char* filename, const char* mode){
    HANDLE hFile = 0;
    int access = 0;
    int creation = 0;

    if(strcmp(mode, "r") == 0){
        access |= GENERIC_READ;
        creation |= OPEN_EXISTING;
    }
    else if(strcmp(mode, "w") == 0){
        access |= GENERIC_WRITE;
        creation |= CREATE_ALWAYS;
    }
    else if(strcmp(mode, "r+") == 0){
        access |= GENERIC_READ | GENERIC_WRITE;
        creation |= TRUNCATE_EXISTING;
    }
    else if(strcmp(mode, "w+") == 0){
        access |= GENERIC_READ | GENERIC_WRITE;
        creation |= CREATE_ALWAYS;
    }
    
    hFile = CreateFileA(
        filename,
        access,
        0,
        0,
        creation,
        0,
        0
    );
    if(hFile == INVALID_HANDLE_VALUE){
        return 0;
    }
    return (FILE*)hFile;
}

int fread(void* buffer, int size, int count, FILE* stream){
    int read = 0;
    if(!ReadFile(
        (HANDLE)stream,
        buffer,
        size * count,
        &read,
        0
    )){
        return 0;
    }
    return read;
}

int fwrite(const void* buffer, int size, int count, FILE* stream){
    int written = 0;
    if(!WriteFile(
        (HANDLE)stream,
        buffer,
        size * count,
        &written,
        0
    )){
        return 0;
    }
    return written;
}

int fclose(FILE* fp){
    return CloseHandle((HANDLE)fp);
}

int fseek(FILE* fp, int offset, int set){
    return SetFilePointer((HANDLE)fp, offset, 0, set);
}

#else

static long open(const char* pathname, int flags, int mode){
    long ret;
    asm("syscall"
        : "=a"(ret)
        : "a"(2), "D"(pathname), "S"((long)flags), "d"((long)mode)
        : "rcx", "r11", "memory");
    return ret;
}

static long read(int fd, void* buffer, size_t size){
    long ret;
    asm("syscall"
        : "=a"(ret)
        : "a"(0), "D"((long)fd), "S"(buffer), "d"(size)
        : "rcx", "r11", "memory");
    return ret;
}

static long write(int fd, const void* buffer, size_t size){
    long ret;
    asm("syscall"
        : "=a"(ret)
        : "a"(1), "D"((long)fd), "S"(buffer), "d"(size)
        : "rcx", "r11", "memory");
    return ret;
}

static long close(int fd){
    long ret;
    asm("syscall"
        : "=a"(ret)
        : "a"(3), "D"((long)fd)
        : "rcx", "r11", "memory");
    return ret;
}

static long lseek(int fd, int offset, int mode){
    long ret;
    asm("syscall"
        : "=a"(ret)
        : "a"(8), "D"((long)fd), "S"((long)offset), "d"((long)mode)
        : "rcx", "r11", "memory");
    return ret;
}

FILE *fopen(const char* filename, const char* mode){
    int flags = 0;
    int fd = -1;
    int access = 00700; //user rwx

#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR   2
#define O_CREAT  0100
#define O_TRUNC  01000
#define O_APPEND 02000

    if(strcmp(mode, "r") == 0){
        flags |= O_RDONLY;
    }
    else if(strcmp(mode, "w") == 0){
        flags |= O_WRONLY | O_CREAT | O_TRUNC;
    }
    else if(strcmp(mode, "r+") == 0){
        flags |= O_RDWR;
    }
    else if(strcmp(mode, "w+") == 0){
        flags |= O_RDWR | O_CREAT | O_TRUNC;
    }

    fd = open(filename, flags, access);
    return (FILE*)(long)fd;
}

int fread(void* buffer, size_t size, size_t count, FILE* stream){
    return read((int)(long)stream, buffer, size * count);
}

int fwrite(const void* buffer, size_t size, size_t count, FILE* stream){
    return write((int)(long)stream, buffer, size * count);
}

int fclose(FILE* fp){
    return close((int)(long)fp);
}

int fseek(FILE* fp, int offset, int set){
    return lseek((int)(long)fp, offset, set);
}
#endif