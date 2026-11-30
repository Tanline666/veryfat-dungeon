#ifndef MSL_FILE_POS_H
#define MSL_FILE_POS_H
#include <types.h>

#include <MSL/internal/file_io.h>
#ifdef __cplusplus
extern "C" {
#endif

size_t __fwrite(const void* ptr, size_t memb_size, size_t num_memb, FILE* file);
long int ftell(FILE*);

typedef struct {
    char* CharStr;
    size_t MaxCharCount;
    size_t CharsWritten;
} __OutStrCtrl;

#ifdef __cplusplus
}
#endif
#endif
