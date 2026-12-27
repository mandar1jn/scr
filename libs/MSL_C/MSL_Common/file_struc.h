#ifndef __MSL_FILE_STRUC_H
#define __MSL_FILE_STRUC_H

#include <ansi_parms.h>

struct __file_modes {
    char temp;
    // TODO: figure out offsets
    // unsigned int open_mode;
    // __offset(0x0);
    // unsigned int io_mode;
    // __offset(0x0);
    // unsigned int buffer_mode;
    // __offset(0x0);
    // unsigned int file_kind;
    // __offset(0x0);
    // unsigned int file_orientation;
    // __offset(0x0);
    // unsigned int binary_io;
};

struct __file_state {
    char temp;
    // unsigned int io_state;
    // __offset(0x0);
    // unsigned int free_buffer;
    // __offset(0x1);
    // unsigned char eof;
    // unsigned char error;
};

struct _FILE {
    unsigned long handle;
    struct __file_modes mode;
    struct __file_state state;
    unsigned char is_dynamically_allocated;
    unsigned char char_buffer;
    unsigned char char_buffer_overflow;
    unsigned long position;
    unsigned char* buffer;
    unsigned long buffer_size;
    unsigned char* buffer_ptr;
    unsigned long buffer_len;
    unsigned long buffer_alignment;
    unsigned long saved_buffer_len;
    unsigned long buffer_pos;
    int (*position_proc)(unsigned long file, unsigned long* position, int mode, void* ref_con);
    int (*read_proc)(unsigned long file, unsigned char* buff, unsigned long* count, void* ref_con);
    int (*write_proc)(unsigned long file, unsigned char* buff, unsigned long* count, void* ref_con);
    int (*close_proc)(unsigned long file);
    void* ref_con;
    struct _FILE* next_file_struct;
};

typedef struct _FILE FILE;

extern FILE __files[];

#define stdin (&__std(__files[0]))
#define stdout (&__std(__files[1]))
#define stderr (&__std(__files[2]))

#endif
