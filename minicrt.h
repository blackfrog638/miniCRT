#ifndef __MINI_CRT_H__
#define __MINI_CRT_H__

#ifdef __cplusplus
extern "C" {
#endif

//malloc
#ifndef NULL
#define NULL (0)
#endif

typedef unsigned long size_t;

void free(void* ptr);
void* malloc(size_t size);
static void* brk(void* end_data_segment);
int mini_crt_heap_init();

char* itoa(int n, char* str, int radix);
int strcmp(const char* src, const char* dst);
char* strcpy(char* dest, const char* src);
size_t strlen(const char* str);

typedef int FILE;
#define EOF (-1)

#ifdef WIN32
#define stdin ((FILE*)GetStdHandle(STD_INPUT_HANDLE))
#define stdout ((FILE*)GetStdHandle(STD_OUTPUT_HANDLE))
#define stderr ((FILE*)GetStdHandle(STD_ERROR_HANDLE))
#else
#define stdin ((FILE*)0)
#define stdout ((FILE*)1)
#define stderr ((FILE*)2)
#endif

int mini_crt_io_init();
FILE* fopen(const char* filename, const char* mode);
int fread(void* buffer, size_t size, size_t count, FILE* stream);
int fwrite(const void* buffer, size_t size, size_t count, FILE* stream);
int fclose(FILE* fp);
int fseek(FILE* fp, int offset, int set);

//printf
int fputc(int ch, FILE* stream);
int fputs(const char* str, FILE* stream);
int printf(const char* format, ...);
int fprintf(FILE* stream, const char* format, ...);

//internal
void do_global_ctors();
void mini_crt_call_exit_routine();

//atexit
typedef void (*atexit_func_t)(void);
int atexit(atexit_func_t func);

#ifdef __cplusplus
}
#endif

#endif //__MINI_CRT_H__