
#include<stdio.h>
#include<stdlib.h>


void __attribute__ ((noreturn)) panic(const int line, const char* file, const char *str){
    fprintf(stderr, "PANIC %s:%i: %s.\n", file, line, str);
    exit(1); // exits
}

