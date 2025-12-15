# minicrt

> 手搓支持win32与Linux的C运行时库

包含入口、堆分配、输出、文件操作、字符串

## 编译+创建静态库
### Linux
```sh
gcc -c -fno-builtin -nostdlib -fno-stack-protector entry.c malloc.c string.c printf.c stdio.c
ar -rs minicrt.a malloc.o printf.o stdio.o string.o
```

### Windows
```sh
cl /c /DWIN32 /GS- entry.c malloc.c string.c printf.c stdio.c
lib entry.onj malloc.obj printf.obj stdio.obj string.obj /OUT:minicrt.lib
```

## 编译/运行测试
### Linux
```sh
gcc -c -ggdb -fno-builtin -nostdlib -fno-stack-protector test.c
./test arg1 arg2 123
```

### Windows
```sh
cl /c /DWIN32 test.c
link test.obj minicrt.lib kernel32.lib /NODEFAULTLIB /entry:mini_crt_entry
dir test.exe
```
