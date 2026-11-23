#ifndef MSL_STRING_H
#define MSL_STRING_H
#include <types.h>

#include <MSL/extras.h>
#include <MSL/internal/mem.h>

#ifdef __cplusplus
extern "C" {
#endif

char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, size_t n);

char* strcat(char*, const char*);
char* strncat(char*, const char*, size_t);

int strcmp(const char* str1, const char* str2);
int strncmp(const char* str1, const char* str2, size_t n);

char* strchr(const char*, int);
char* strstr(const char*, const char*);

size_t strlen(const char*);

#ifdef __cplusplus
}
#endif
#endif
