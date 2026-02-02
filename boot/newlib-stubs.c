// newlib-stubs.c （修正版）
#include <sys/stat.h>
#include <unistd.h>
#include <stdint.h>

// QEMU virt 的 test output 设备地址
#define VIRT_TEST_OUT ((volatile uint32_t*)0x10000000)

// _write: newlib 调用此函数输出 printf 内容
int _write(int fd, const void* buf, size_t count) {
    if (fd != 1 && fd != 2) {
        return -1; // 只支持 stdout(1) 和 stderr(2)
    }

    const char* cbuf = (const char*)buf;
    for (size_t i = 0; i < count; ++i) {
        // 写入每个字符到 QEMU test device
        *VIRT_TEST_OUT = (uint32_t)cbuf[i];
    }
    return (int)count;
}

/* === GLOBAL heap pointer (in .bss) === */
void* _sbrk(int incr) {
    extern char __heap_start[];
    extern char __heap_end[];
    static char* curbrk = __heap_start;

    if ((curbrk + incr < __heap_start) || (curbrk + incr > __heap_end)) {
        return (void*)(-1);
    }

    curbrk += incr;
    return (void*)(curbrk - incr);
}

int _close(int fd) { (void)fd; return -1; }
int _fstat(int fd, struct stat* st) {
    (void)fd; st->st_mode = S_IFCHR; return 0;
}
int _isatty(int fd) { return (fd == 1 || fd == 2); }
int _lseek(int fd, off_t ptr, int dir) { (void)fd; (void)ptr; (void)dir; return -1; }
int _read(int fd, void* buf, size_t count) { (void)fd; (void)buf; (void)count; return 0; }

void _exit(int status) {
    (void)status;
    while (1) __asm__ volatile ("wfi");
}
