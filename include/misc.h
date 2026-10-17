#ifndef MISC_H
#define MISC_H

#define PANIC(str) panic(__LINE__,__FILE__, str)

void __attribute__ ((noreturn)) panic(const int line, const char *file, const char *str);

#endif //MISC_H
