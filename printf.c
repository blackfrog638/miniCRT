#include "minicrt.h"

int fputc(int c, FILE* stream){
    if(fwrite(&c, 1, 1, stream) != 1){
        return EOF;
    }
    else{
        return c;
    }
}

int fputs(const char* str, FILE* stream){
    int len = strlen(str);
    if(fwrite(str, 1, len, stream) != len){
        return EOF;
    }
    else{
        return len;
    }
}

#define va_list __builtin_va_list
#define va_start __builtin_va_start
#define va_arg __builtin_va_arg
#define va_end __builtin_va_end

#ifdef WIN32
#include <windows.h>
#else
#endif

int vfprintf(FILE* stream, const char* format, va_list arglist){
    int translating = 0;
    int ret = 0;
    const char* p = 0;
    for(p = format; *p != '\0'; ++p){
        switch(*p){
            case '%':
                if(translating){
                    translating = 1;
                }
                else{
                    if(fputc('%', stream) == EOF){
                        return EOF;
                    }
                    ++ret;
                    translating = 0;
                }
                break;
            case 'd':
                if(translating){
                    char buf[32] = {0};
                    translating = 0;
                    itoa(va_arg(arglist, int), buf, 10);
                    if(fputs(buf, stream) < 0){
                        return EOF;
                    }
                    ret += strlen(buf);
                }
                else{
                    if(fputc(*p, stream) < 0){
                        return EOF;
                    }
                    ++ret;
                }
                break;
            case 's':
                if(translating){
                    const char* str = va_arg(arglist, const char*);
                    translating = 0;
                    if(fputs(str, stream) < 0){
                        return EOF;
                    }
                    ret += strlen(str);
                }
                else{
                    if(fputc(*p, stream) < 0){
                        return EOF;
                    }
                    ++ret;
                }
                break;
            default:
                if(translating){
                    translating = 0;
                }
                if(fputc(*p, stream) < 0){
                    return EOF;
                }
                ++ret;
                break;
        }
    }
    return ret;
}

int printf(const char* format, ...){
    int ret = 0;
    va_list arglist;
    va_start(arglist, format);
    ret = vfprintf(stdout, format, arglist);
    va_end(arglist);
    return ret;
}

int fprintf(FILE* stream, const char* format, ...){
    int ret = 0;
    va_list arglist;
    va_start(arglist, format);
    ret = vfprintf(stream, format, arglist);
    va_end(arglist);
    return ret;
}