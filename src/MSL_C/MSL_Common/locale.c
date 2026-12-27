#include "locale.h"

#include <ctype.h>
#include <stdlib.h>
#include <wctype.h>

struct _loc_ctype_cmpt {
    char CmptName[0x8];
    unsigned short* ctype_map_ptr;
    unsigned char* upper_map_ptr;
    unsigned char* lower_map_ptr;
    unsigned short* wctype_map_ptr;
    wchar_t* wupper_map_ptr;
    wchar_t* wlower_map_ptr;
    int (*decode_mb)(wchar_t*, char*, unsigned long);
    int (*encode_wc)(char*, wchar_t);
};

struct _loc_coll_cmpt {
    char CmptName[0x8];
    int char_start_value;
    int char_coll_tab_size;
    short char_spec_accents;
    unsigned short* char_coll_table_ptr;
    unsigned short* wchar_coll_seq_ptr;
};

struct _loc_mon_cmpt {
    char CmptName[0x8];
    char* mon_decimal_point;
    char* mon_thousands_sep;
    char* mon_grouping;
    char* positive_sign;
    char* negative_sign;
    char* currency_symbol;
    char frac_digits;
    char p_cs_precedes;
    char n_cs_precedes;
    char p_sep_by_space;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
    char* int_curr_symbol;
    char int_frac_digits;
    char int_p_cs_precedes;
    char int_n_cs_precedes;
    char int_p_sep_by_space;
    char int_n_sep_by_space;
    char int_p_sign_posn;
    char int_n_sign_posn;
};

struct _loc_num_cmpt {
    char CmptName[0x8];
    char* decimal_point;
    char* thousands_sep;
    char* grouping;
};

struct _loc_time_cmpt {
    char CmptName[0x8];
    char* am_pm;
    char* DateTime_Format;
    char* Twelve_hr_format;
    char* Date_Format;
    char* Time_Format;
    char* Day_Names;
    char* MonthNames;
    char* TimeZone;
};

struct __locale {
    struct __locale* next_locale;
    char locale_name[0x30];
    struct _loc_coll_cmpt* coll_cmpt_ptr;
    struct _loc_ctype_cmpt* ctype_cmpt_ptr;
    struct _loc_mon_cmpt* mon_cmpt_ptr;
    struct _loc_num_cmpt* num_cmpt_ptr;
    struct _loc_time_cmpt* time_cmpt_ptr;
};

struct lconv __lconv = { ".", "", "", "", "", "", "", "", "", 127, 127, 127, 127, 127, 127, 127, "", 127, 127, 127, 127, 127, 127,
    127 };

struct _loc_ctype_cmpt _loc_ctyp_C = { "C", (unsigned short*)&__ctype_mapC[0], (unsigned char*)&__upper_mapC[0],
    (unsigned char*)&__lower_mapC[0], (unsigned short*)&__wctype_mapC[0], (wchar_t*)&__wupper_mapC[0],
    (wchar_t*)&__wlower_mapC[0], __mbtowc_noconv, __wctomb_noconv };

unsigned short char_coll_tableC[0x60] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
    0x0F, 0x10, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x2B, 0x2D,
    0x2F, 0x31, 0x33, 0x35, 0x37, 0x39, 0x3B, 0x3D, 0x3F, 0x41, 0x43, 0x45, 0x47, 0x49, 0x4B, 0x4D, 0x4F, 0x51, 0x53, 0x55, 0x57,
    0x59, 0x5B, 0x5D, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x00, 0x2C, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3A, 0x3C, 0x3E, 0x40, 0x42,
    0x44, 0x46, 0x48, 0x4A, 0x4C, 0x4E, 0x50, 0x52, 0x54, 0x56, 0x58, 0x5A, 0x5C, 0x5E, 0x1D, 0x1E, 0x1F, 0x20 };

struct _loc_coll_cmpt _loc_coll_C = { "C", 0x20, 0x6E, 0, (unsigned short*)&char_coll_tableC[0], 0 };

struct _loc_mon_cmpt _loc_mon_C = { "C", "", "", "", "", "", "", 127, 127, 127, 127, 127, 127, 127, "", 127, 127, 127, 127, 127,
    127, 127 };

struct _loc_num_cmpt _loc_num_C = { "C", ".", "", "" };

struct _loc_time_cmpt _loc_tim_C = { "C", "AM|PM", "%a %b %e %T %Y", "%I:%M:%S %p", "%m/%d/%y", "%T",
    "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|"
    "Sat|Saturday",
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|"
    "Aug|August|Sep|September|Oct|October|Nov|November|Dec|December",
    "" };

struct __locale _current_locale = { 0, "C", &_loc_coll_C, &_loc_ctyp_C, &_loc_mon_C, &_loc_num_C, &_loc_tim_C };

struct lconv* localeconv(void) {
    __lconv.decimal_point = _current_locale.num_cmpt_ptr->decimal_point;
    __lconv.thousands_sep = _current_locale.num_cmpt_ptr->thousands_sep;
    __lconv.grouping = _current_locale.num_cmpt_ptr->grouping;
    __lconv.mon_decimal_point = _current_locale.mon_cmpt_ptr->mon_decimal_point;
    __lconv.mon_thousands_sep = _current_locale.mon_cmpt_ptr->mon_thousands_sep;
    __lconv.mon_grouping = _current_locale.mon_cmpt_ptr->mon_grouping;
    __lconv.positive_sign = _current_locale.mon_cmpt_ptr->positive_sign;
    __lconv.negative_sign = _current_locale.mon_cmpt_ptr->negative_sign;
    __lconv.currency_symbol = _current_locale.mon_cmpt_ptr->currency_symbol;
    __lconv.frac_digits = _current_locale.mon_cmpt_ptr->frac_digits;
    __lconv.p_cs_precedes = _current_locale.mon_cmpt_ptr->p_cs_precedes;
    __lconv.n_cs_precedes = _current_locale.mon_cmpt_ptr->n_cs_precedes;
    __lconv.p_sep_by_space = _current_locale.mon_cmpt_ptr->p_sep_by_space;
    __lconv.n_sep_by_space = _current_locale.mon_cmpt_ptr->n_sep_by_space;
    __lconv.p_sign_posn = _current_locale.mon_cmpt_ptr->p_sign_posn;
    __lconv.n_sign_posn = _current_locale.mon_cmpt_ptr->n_sign_posn;
    __lconv.int_curr_symbol = _current_locale.mon_cmpt_ptr->int_curr_symbol;
    __lconv.int_frac_digits = _current_locale.mon_cmpt_ptr->int_frac_digits;
    __lconv.int_p_cs_precedes = _current_locale.mon_cmpt_ptr->int_p_cs_precedes;
    __lconv.int_n_cs_precedes = _current_locale.mon_cmpt_ptr->int_n_cs_precedes;
    __lconv.int_p_sep_by_space = _current_locale.mon_cmpt_ptr->int_p_sep_by_space;
    __lconv.int_n_sep_by_space = _current_locale.mon_cmpt_ptr->int_n_sep_by_space;
    __lconv.int_p_sign_posn = _current_locale.mon_cmpt_ptr->int_p_sign_posn;
    __lconv.int_n_sign_posn = _current_locale.mon_cmpt_ptr->int_n_sign_posn;
    return &__lconv;
}
