#ifndef MSL_FILE_IO_H
#define MSL_FILE_IO_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} __file_modes;

typedef struct {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    u8 eof;
    u8 error;
} __file_state;

typedef struct _FILE FILE;

typedef int (*__pos_proc)(u32 file, u32* position, int mode, void* ref_con);
typedef int (*__io_proc)(u32 file, unsigned char* buff, size_t* count,
                         void* ref_con);
typedef int (*__close_proc)(u32 file);

typedef struct _FILE {
    u32 handle;
    __file_modes mode;
    __file_state state;

    u8 is_dynamically_allocated;
    u8 char_buffer;
    u8 char_buffer_overflow;
    u8 ungetc_buffer[2];
    wchar_t ungetwc_buffer[2];

    u32 position;
    u8* buffer;
    u32 buffer_size;
    u8* buffer_ptr;
    u32 buffer_len;
    u32 buffer_alignment;
    u32 saved_buffer_len;
    u32 buffer_pos;
    __pos_proc position_proc;
    __io_proc read_proc;
    __io_proc write_proc;
    __close_proc close_proc;
    void* ref_con;

    FILE* next_file_struct;
} _FILE;

int fclose(FILE*);
int fflush(FILE*);

extern FILE __files[];

#ifndef stdin
#define stdin (&__files[0])
#endif

#ifndef stdout
#define stdout (&__files[1])
#endif

#ifdef __cplusplus
}
#endif
#endif
