#include <sys/stat.h>

#include "usart.h"

// start snippet write
int _write(int file, const char *text, int length)
{
    (void)file;
    for (int i = 0; i < length; i++) {
        send_char(text[i]);
    }
    return length;
}
// end snippet write

// start snippet memory
#define ROOM_FOR_THE_STACK  4096

extern char _bss_end, _stack_top;

void *_sbrk(int bytes)
{
    static char *end_of_heap = &_bss_end;

    char *start = end_of_heap;
    if (start + bytes > &_stack_top - ROOM_FOR_THE_STACK) {
        return (void *)-1;
    }
    end_of_heap += bytes;
    return start;
}
// end snippet memory

// start snippet questions
int _isatty(int file) { (void)file; return 1; }
int _fstat(int file, struct stat *info) { (void)file; info->st_mode = S_IFCHR; return 0; }
int _read(int file, char *text, int length) { (void)file; (void)text; (void)length; return 0; }
int _lseek(int file, int offset, int from) { (void)file; (void)offset; (void)from; return 0; }
int _close(int file) { (void)file; return -1; }
int _getpid(void) { return 1; }
int _kill(int program, int signal) { (void)program; (void)signal; return -1; }
void _exit(int answer) { (void)answer; while (1) { } }
// end snippet questions
