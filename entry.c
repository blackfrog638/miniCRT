#include "minicrt.h"

#ifdef WIN32
#include <windows.h>
#endif

extern int main(int argc, char* argv[]);
void exit(int);

static void crt_fatal_error(const char* msg)
{
    //printf("fatal error: %s", msg);
    exit(1);
}

void mini_crt_entry(void)
{
    int ret;

#ifdef WIN32
    int flag = 0;
    int argc = 0;
    char* argv[16];
    char * cl GetCommandLineA();

    argv[0] = cl;
    argc++;
    while(*cl){
        if(*cl == '\"'){
            if(flag == 0){
                flag = 1;
            }
            else{
                flag = 0;
            }
        }
        else if(*cl == ' ' && flag == 0){
            if(*(cl+1)){
                argv[argc] = cl + 1;
                argc++;
            }
            *cl = '\0';
        }
        cl++;
    }
#else
    int argc;
    char** argv;
    char* rbp_reg = 0;
    asm("movq %%rbp, %0 \n" : "=r"(rbp_reg));

    argc = *(int*)(rbp_reg + 8);
    argv = (char**)(rbp_reg + 16);

#endif

    if(!mini_crt_heap_init()){
        crt_fatal_error("heap init failed!");
    }
    if(!mini_crt_io_init()){
        crt_fatal_error("io init failed!");
    }

    ret = main(argc, argv);
    exit(ret);
}

void exit(int exitCode){
#ifdef WIN32
    ExitProcess(exitCode);
#else
    long ret = exitCode;
    asm(
        "movq %0, %%rdi \n\t"
        "movq $60, %%rax \n\t"
        "syscall      \n\t"
        "hlt            \n\t"::"m"(ret));
#endif
}