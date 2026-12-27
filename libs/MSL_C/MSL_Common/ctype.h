#ifndef __MSL_CTYPE_H
#define __MSL_CTYPE_H

#define ctype_alpha 0x0001
#define ctype_blank 0x0002
#define ctype_cntrl 0x0004
#define ctype_digit 0x0008
#define ctype_graph 0x0010
#define ctype_lower 0x0020
#define ctype_print 0x0040
#define ctype_punct 0x0080
#define ctype_space 0x0100
#define ctype_upper 0x0200
#define ctype_xdigit 0x0400

#define ctype_alnum (ctype_alpha | ctype_digit)

extern const unsigned short __ctype_mapC[0x100];
extern const unsigned char __lower_mapC[0x100];
extern const unsigned char __upper_mapC[0x100];

// TODO: according to
// https://www.nxp.com/docs/en/reference-manual/MSL_C_Reference.pdf technically
// all macros
int isalnum(int c);
int isalpha(int c);
int isblank(int c);
int iscntrl(int c);
int isdigit(int c);
int isgraph(int c);
int islower(int c);
int isprint(int c);
int ispunct(int c);
int isspace(int c);
int isupper(int c);
int isxdigit(int c);
// Not macros
int tolower(int c);
int toupper(int c);

#endif
