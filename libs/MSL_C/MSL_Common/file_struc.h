#ifndef __MSL_FILE_STRUC_H
#define __MSL_FILE_STRUC_H

#include <ansi_parms.h>

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file
};

enum __open_modes {
    __must_exist,
    __create_if_necessary,
    __create_or_truncate
};

enum __file_orientation {
    __unoriented,
    __char_oriented,
    __wide_oriented
};

enum __io_modes {
    __read = 1,
    __write = 2,
    __read_write = 3,
    __append = 4
};

typedef struct __file_modes {
    unsigned int open_mode        : 2;
    unsigned int io_mode          : 3;
    unsigned int buffer_mode      : 2;
    unsigned int file_kind        : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io        : 1;
} __file_modes;

enum __io_states {
    __neutral,
    __writing,
    __reading,
    __rereading
};

typedef struct __file_state {
    unsigned int io_state    : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} __file_state;

struct _FILE {
    unsigned long handle;
    struct __file_modes mode;
    struct __file_state state;
    unsigned char is_dynamically_allocated;
    unsigned char char_buffer;
    unsigned char char_buffer_overflow;
    unsigned char ungetc_buffer[0x2];
    unsigned short ungetwc_buffer[0x2];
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
