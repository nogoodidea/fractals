#ifndef MISC_H
#define MISC_H

// limits and the like
#define SCALE_X_MIN  -2.00
#define SCALE_X_MAX   0.47
#define SCALE_Y_MIN  -1.12
#define SCALE_Y_MAX   1.12

#define ZOOM_MIN      0.50
#define ZOOM_MAX      1000000.0

#define PANIC(str) panic(__LINE__,__FILE__, str)

void __attribute__ ((noreturn)) panic(const int line, const char *file, const char *str);

#endif //MISC_H
