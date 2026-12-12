#include "locale.h"
#include "ctype.h"
#include "stdlib.h"
#include "wctype.h"

struct lconv __lconv = {".", "",  "",  "",  "",  "",  "",  "",
                        "",  127, 127, 127, 127, 127, 127, 127,
                        "",  127, 127, 127, 127, 127, 127, 127};

struct _loc_ctype_cmpt _loc_ctyp_C = {"C",
                                      &__ctype_mapC[0],
                                      &__upper_mapC[0],
                                      &__lower_mapC[0],
                                      &__wctype_mapC[0],
                                      &__wupper_mapC[0],
                                      &__wlower_mapC[0],
                                      __mbtowc_noconv,
                                      __wctomb_noconv};

unsigned short char_coll_tableC[0x60] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c,
    0x0d, 0x0e, 0x0f, 0x10, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2a, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x2b, 0x2d, 0x2f,
    0x31, 0x33, 0x35, 0x37, 0x39, 0x3b, 0x3d, 0x3f, 0x41, 0x43, 0x45, 0x47,
    0x49, 0x4b, 0x4d, 0x4f, 0x51, 0x53, 0x55, 0x57, 0x59, 0x5b, 0x5d, 0x18,
    0x19, 0x1a, 0x1b, 0x1c, 0x00, 0x2c, 0x2e, 0x30, 0x32, 0x34, 0x36, 0x38,
    0x3a, 0x3c, 0x3e, 0x40, 0x42, 0x44, 0x46, 0x48, 0x4a, 0x4c, 0x4e, 0x50,
    0x52, 0x54, 0x56, 0x58, 0x5a, 0x5c, 0x5e, 0x1d, 0x1e, 0x1f, 0x20};

struct _loc_coll_cmpt _loc_coll_C = {
    "C", 0x20, 0x6E, 0, (unsigned short *)&char_coll_tableC[0], 0};

struct _loc_mon_cmpt _loc_mon_C = {"C", "",  "",  "",  "",  "",  "", 127,
                                   127, 127, 127, 127, 127, 127, "", 127,
                                   127, 127, 127, 127, 127, 127};

struct _loc_num_cmpt _loc_num_C = {"C", ".", "", ""};

struct _loc_time_cmpt _loc_tim_C = {
    "C",
    "AM|PM",
    "%a %b %e %T %Y",
    "%I:%M:%S %p",
    "%m/%d/%y",
    "%T",
    "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|"
    "Sat|Saturday",
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|"
    "Aug|August|Sep|September|Oct|October|Nov|November|Dec|December",
    ""};

struct __locale _current_locale = {
    0, "C", &_loc_coll_C, &_loc_ctyp_C, &_loc_mon_C, &_loc_num_C, &_loc_tim_C};

struct lconv *localeconv(void) {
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
