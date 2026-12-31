#include "../runtime/slop_runtime.h"
#include "slop_literal_order.h"

static const slop_string snarl_literal_order_XSD_INT_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#integer");
static const slop_string snarl_literal_order_XSD_DATE_TIME_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#dateTime");
static const slop_string snarl_literal_order_XSD_DATE_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#date");
static const slop_string snarl_literal_order_XSD_DOUBLE_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#double");
static const slop_string snarl_literal_order_XSD_DECIMAL_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#decimal");
static const slop_string snarl_literal_order_XSD_BYTE_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#byte");
static const slop_string snarl_literal_order_XSD_UNSIGNED_LONG_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#unsignedLong");
static const slop_string snarl_literal_order_XSD_TIME_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#time");
static const slop_string snarl_literal_order_XSD_DURATION_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#duration");
static const slop_string snarl_literal_order_XSD_YEAR_MONTH_DURATION_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#yearMonthDuration");
static const slop_string snarl_literal_order_XSD_G_YEAR_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#gYear");
static const slop_string snarl_literal_order_XSD_G_MONTH_DAY_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#gMonthDay");
static const slop_string snarl_literal_order_XSD_HEX_BINARY_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#hexBinary");
static const slop_string snarl_literal_order_XSD_BASE64_BINARY_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#base64Binary");
static const slop_string snarl_literal_order_XSD_ANY_URI_T = SLOP_STR("http://www.w3.org/2001/XMLSchema#anyURI");

uint8_t snarl_literal_order_datatype_is_integer(slop_string dt);
uint8_t snarl_literal_order_datatype_is_numeric(slop_string dt);
uint8_t snarl_literal_order_datatype_is_date_time(slop_string dt);
uint8_t snarl_literal_order_datatype_is_gregorian(slop_string dt);
uint8_t snarl_literal_order_digit_at(slop_string s, int64_t i);
int64_t snarl_literal_order_digits_end(slop_string s, int64_t i);
int64_t snarl_literal_order_sign_end(slop_string s, int64_t i);
uint8_t snarl_literal_order_byte_in(slop_string s, int64_t i, slop_string set);
int64_t snarl_literal_order_magnitude_order(slop_string a, int64_t a_start, int64_t a_end, slop_string b, int64_t b_start, int64_t b_end);
uint8_t snarl_literal_order_magnitude_at_most(slop_string s, int64_t start, int64_t end, slop_string limit);
uint8_t snarl_literal_order_integer_lexical_valid(slop_string s, slop_string neg_limit, slop_string pos_limit, uint8_t allow_zero);
uint8_t snarl_literal_order_integer_type_lexical_valid(slop_string s, slop_string dt);
int64_t snarl_literal_order_integer_order(slop_string a, slop_string b);
int64_t snarl_literal_order_decimal_end(slop_string s, int64_t i);
uint8_t snarl_literal_order_decimal_lexical_valid(slop_string s);
uint8_t snarl_literal_order_float_lexical_valid(slop_string s);
int64_t snarl_literal_order_two_digits(slop_string s, int64_t i);
int64_t snarl_literal_order_days_in_month(int64_t year, int64_t month);
int64_t snarl_literal_order_days_from_civil(int64_t year, int64_t month, int64_t day);
snarl_literal_order_Instant snarl_literal_order_invalid_instant(void);
snarl_literal_order_ClockTime snarl_literal_order_parse_clock_time(slop_string s, int64_t i);
snarl_literal_order_ZoneOffset snarl_literal_order_parse_zone(slop_string s, int64_t i);
int64_t snarl_literal_order_year_end(slop_string s);
snarl_literal_order_Instant snarl_literal_order_parse_instant(slop_string s, uint8_t with_time);
snarl_literal_order_Instant snarl_literal_order_parse_date_time(slop_string s, slop_string dt);
uint8_t snarl_literal_order_time_lexical_valid(slop_string s);
uint8_t snarl_literal_order_gregorian_lexical_valid(slop_string s, slop_string dt);
int64_t snarl_literal_order_duration_stage(slop_string s, int64_t i, uint8_t in_time);
uint8_t snarl_literal_order_duration_lexical_valid(slop_string s, uint8_t year_month, uint8_t day_time);
uint8_t snarl_literal_order_hex_binary_lexical_valid(slop_string s);
uint8_t snarl_literal_order_base64_binary_lexical_valid(slop_string s);
uint8_t snarl_literal_order_lexical_form_is_valid(slop_string lexical, slop_string datatype_iri);
slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_ints(int64_t a, int64_t b);
slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_floats(double a, double b);
slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_instants(snarl_literal_order_Instant a, snarl_literal_order_Instant b);
slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_numerics(slop_string lex_a, slop_string dt_a, slop_string lex_b, slop_string dt_b);
slop_string snarl_literal_order_literal_datatype(slop_rdf_rdf_Literal lit);
slop_rdf_xsd_XsdCompareResult snarl_literal_compare(slop_arena* arena, slop_rdf_rdf_Term a, slop_rdf_rdf_Term b);

uint8_t snarl_literal_order_datatype_is_integer(slop_string dt) {
    return ((string_eq(dt, slop_rdf_vocab_XSD_INTEGER)) || (string_eq(dt, slop_rdf_vocab_XSD_LONG)) || (string_eq(dt, slop_rdf_vocab_XSD_INT)) || (string_eq(dt, slop_rdf_vocab_XSD_SHORT)) || (string_eq(dt, slop_rdf_vocab_XSD_BYTE)) || (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_LONG)) || (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_INT)) || (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_SHORT)) || (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_BYTE)) || (string_eq(dt, slop_rdf_vocab_XSD_NON_NEGATIVE_INTEGER)) || (string_eq(dt, slop_rdf_vocab_XSD_POSITIVE_INTEGER)) || (string_eq(dt, slop_rdf_vocab_XSD_NEGATIVE_INTEGER)) || (string_eq(dt, slop_rdf_vocab_XSD_NON_POSITIVE_INTEGER)));
}

uint8_t snarl_literal_order_datatype_is_numeric(slop_string dt) {
    return ((snarl_literal_order_datatype_is_integer(dt)) || (string_eq(dt, slop_rdf_vocab_XSD_DECIMAL)) || (string_eq(dt, slop_rdf_vocab_XSD_FLOAT)) || (string_eq(dt, slop_rdf_vocab_XSD_DOUBLE)));
}

uint8_t snarl_literal_order_datatype_is_date_time(slop_string dt) {
    return (string_eq(dt, slop_rdf_vocab_XSD_DATE_TIME) || string_eq(dt, slop_rdf_vocab_XSD_DATE_TIME_STAMP));
}

uint8_t snarl_literal_order_datatype_is_gregorian(slop_string dt) {
    return ((string_eq(dt, slop_rdf_vocab_XSD_G_YEAR)) || (string_eq(dt, slop_rdf_vocab_XSD_G_YEAR_MONTH)) || (string_eq(dt, slop_rdf_vocab_XSD_G_MONTH)) || (string_eq(dt, slop_rdf_vocab_XSD_G_MONTH_DAY)) || (string_eq(dt, slop_rdf_vocab_XSD_G_DAY)));
}

uint8_t snarl_literal_order_digit_at(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    return ((std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:116:25")) >= 48) && (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:116:47")) <= 57));
}

int64_t snarl_literal_order_digits_end(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    int64_t _retval = {0};
    {
        int64_t j = i;
        while (snarl_literal_order_digit_at(s, j)) {
            j = (j + 1);
        }
        _retval = j;
        goto _slop_post;
    }
    _slop_post: ;
    SLOP_POST(((_retval >= i)), "(>= $result i)");
    return _retval;
}

int64_t snarl_literal_order_sign_end(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    int64_t _retval = {0};
    if ((std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:140:28")) == 43) || (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:140:50")) == 45)) {
        _retval = (i + 1);
        goto _slop_post;
    } else {
        _retval = i;
        goto _slop_post;
    }
    _slop_post: ;
    SLOP_POST((((_retval >= i) && (_retval <= (i + 1)))), "(and (>= $result i) (<= $result (+ i 1)))");
    return _retval;
}

uint8_t snarl_literal_order_byte_in(slop_string s, int64_t i, slop_string set) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    {
        __auto_type n = string_len(set);
        int64_t k = 0;
        uint8_t found = 0;
        if (i < string_len(s)) {
            while ((k < n) && !(found)) {
                if (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:155:32")) == std_strlib_char_at(set, SLOP_RANGE(int64_t, k, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:155:48"))) {
                    found = 1;
                }
                k = (k + 1);
            }
        }
        return found;
    }
}

int64_t snarl_literal_order_magnitude_order(slop_string a, int64_t a_start, int64_t a_end, slop_string b, int64_t b_start, int64_t b_end) {
    SLOP_PRE(((((a_start >= 0)) && ((a_end > a_start)) && ((b_start >= 0)) && ((b_end > b_start)))), "(and (>= a-start 0) (> a-end a-start) (>= b-start 0) (> b-end b-start))");
    int64_t _retval = {0};
    {
        int64_t za = a_start;
        int64_t zb = b_start;
        int64_t order = 0;
        int64_t k = 0;
        while ((za < (a_end - 1)) && (std_strlib_char_at(a, SLOP_RANGE(int64_t, za, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:177:53")) == 48)) {
            za = (za + 1);
        }
        while ((zb < (b_end - 1)) && (std_strlib_char_at(b, SLOP_RANGE(int64_t, zb, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:178:53")) == 48)) {
            zb = (zb + 1);
        }
        if ((a_end - za) < (b_end - zb)) {
            _retval = -1;
            goto _slop_post;
        } else if ((a_end - za) > (b_end - zb)) {
            _retval = 1;
            goto _slop_post;
        } else {
            while ((k < (a_end - za)) && (order == 0)) {
                if (std_strlib_char_at(a, SLOP_RANGE(int64_t, (za + k), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:184:33")) < std_strlib_char_at(b, SLOP_RANGE(int64_t, (zb + k), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:184:54"))) {
                    order = -1;
                }
                if (std_strlib_char_at(a, SLOP_RANGE(int64_t, (za + k), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:185:33")) > std_strlib_char_at(b, SLOP_RANGE(int64_t, (zb + k), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:185:54"))) {
                    order = 1;
                }
                k = (k + 1);
            }
            _retval = order;
            goto _slop_post;
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval >= -1) && (_retval <= 1))), "(and (>= $result -1) (<= $result 1))");
    return _retval;
}

uint8_t snarl_literal_order_magnitude_at_most(slop_string s, int64_t start, int64_t end, slop_string limit) {
    SLOP_PRE((((start >= 0) && (end > start))), "(and (>= start 0) (> end start))");
    return ((string_len(limit) == 0) || (snarl_literal_order_magnitude_order(s, start, end, limit, 0, string_len(limit)) <= 0));
}

uint8_t snarl_literal_order_integer_lexical_valid(slop_string s, slop_string neg_limit, slop_string pos_limit, uint8_t allow_zero) {
    {
        __auto_type start = snarl_literal_order_sign_end(s, 0);
        {
            __auto_type end = snarl_literal_order_digits_end(s, start);
            if ((end == start) || (end != string_len(s))) {
                return 0;
            } else if (snarl_literal_order_magnitude_at_most(s, start, end, SLOP_STR("0"))) {
                return allow_zero;
            } else if (std_strlib_char_at(s, 0) == 45) {
                return snarl_literal_order_magnitude_at_most(s, start, end, neg_limit);
            } else {
                return snarl_literal_order_magnitude_at_most(s, start, end, pos_limit);
            }
        }
    }
}

uint8_t snarl_literal_order_integer_type_lexical_valid(slop_string s, slop_string dt) {
    if (string_eq(dt, slop_rdf_vocab_XSD_INTEGER)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR(""), SLOP_STR(""), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_LONG)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("9223372036854775808"), SLOP_STR("9223372036854775807"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_INT)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("2147483648"), SLOP_STR("2147483647"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_SHORT)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("32768"), SLOP_STR("32767"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_BYTE)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("128"), SLOP_STR("127"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_LONG)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR("18446744073709551615"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_INT)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR("4294967295"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_SHORT)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR("65535"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_UNSIGNED_BYTE)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR("255"), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_NON_NEGATIVE_INTEGER)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR(""), 1);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_POSITIVE_INTEGER)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR("0"), SLOP_STR(""), 0);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_NEGATIVE_INTEGER)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR(""), SLOP_STR("0"), 0);
    } else if (string_eq(dt, slop_rdf_vocab_XSD_NON_POSITIVE_INTEGER)) {
        return snarl_literal_order_integer_lexical_valid(s, SLOP_STR(""), SLOP_STR("0"), 1);
    } else {
        return 0;
    }
}

int64_t snarl_literal_order_integer_order(slop_string a, slop_string b) {
    SLOP_PRE(((snarl_literal_order_integer_lexical_valid(a, SLOP_STR(""), SLOP_STR(""), 1) && snarl_literal_order_integer_lexical_valid(b, SLOP_STR(""), SLOP_STR(""), 1))), "(and (integer-lexical-valid a \"\" \"\" true) (integer-lexical-valid b \"\" \"\" true))");
    int64_t _retval = {0};
    {
        __auto_type a_start = snarl_literal_order_sign_end(a, 0);
        __auto_type b_start = snarl_literal_order_sign_end(b, 0);
        {
            __auto_type a_negative = ((std_strlib_char_at(a, 0) == 45) && !(snarl_literal_order_magnitude_at_most(a, a_start, string_len(a), SLOP_STR("0"))));
            __auto_type b_negative = ((std_strlib_char_at(b, 0) == 45) && !(snarl_literal_order_magnitude_at_most(b, b_start, string_len(b), SLOP_STR("0"))));
            __auto_type magnitudes = snarl_literal_order_magnitude_order(a, a_start, string_len(a), b, b_start, string_len(b));
            if (a_negative && !(b_negative)) {
                _retval = -1;
                goto _slop_post;
            } else if (b_negative && !(a_negative)) {
                _retval = 1;
                goto _slop_post;
            } else if (a_negative) {
                _retval = (0 - magnitudes);
                goto _slop_post;
            } else {
                _retval = magnitudes;
                goto _slop_post;
            }
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval >= -1) && (_retval <= 1))), "(and (>= $result -1) (<= $result 1))");
    return _retval;
}

int64_t snarl_literal_order_decimal_end(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    int64_t _retval = {0};
    {
        __auto_type int_end = snarl_literal_order_digits_end(s, i);
        if (std_strlib_char_at(s, SLOP_RANGE(int64_t, int_end, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:293:26")) == 46) {
            {
                __auto_type frac_end = snarl_literal_order_digits_end(s, (int_end + 1));
                if ((int_end == i) && (frac_end == (int_end + 1))) {
                    _retval = -1;
                    goto _slop_post;
                } else {
                    _retval = frac_end;
                    goto _slop_post;
                }
            }
        } else {
            if (int_end == i) {
                _retval = -1;
                goto _slop_post;
            } else {
                _retval = int_end;
                goto _slop_post;
            }
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval == -1) || (_retval > i))), "(or (== $result -1) (> $result i))");
    return _retval;
}

uint8_t snarl_literal_order_decimal_lexical_valid(slop_string s) {
    return (snarl_literal_order_decimal_end(s, snarl_literal_order_sign_end(s, 0)) == string_len(s));
}

uint8_t snarl_literal_order_float_lexical_valid(slop_string s) {
    {
        __auto_type len = string_len(s);
        __auto_type mantissa_end = snarl_literal_order_decimal_end(s, snarl_literal_order_sign_end(s, 0));
        if ((string_eq(s, SLOP_STR("NaN"))) || (string_eq(s, SLOP_STR("INF"))) || (string_eq(s, SLOP_STR("+INF"))) || (string_eq(s, SLOP_STR("-INF")))) {
            return 1;
        } else if (mantissa_end < 0) {
            return 0;
        } else if (mantissa_end == len) {
            return 1;
        } else if ((std_strlib_char_at(s, SLOP_RANGE(int64_t, mantissa_end, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:331:29")) == 69) || (std_strlib_char_at(s, SLOP_RANGE(int64_t, mantissa_end, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:331:62")) == 101)) {
            {
                __auto_type exp_start = snarl_literal_order_sign_end(s, (mantissa_end + 1));
                {
                    __auto_type exp_end = snarl_literal_order_digits_end(s, exp_start);
                    return ((exp_end > exp_start) && (exp_end == len));
                }
            }
        } else {
            return 0;
        }
    }
}

int64_t snarl_literal_order_two_digits(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    int64_t _retval = {0};
    {
        __auto_type a = std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:343:25"));
        __auto_type b = std_strlib_char_at(s, SLOP_RANGE(int64_t, (i + 1), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:344:25"));
        if (((a >= 48)) && ((a <= 57)) && ((b >= 48)) && ((b <= 57))) {
            _retval = (((a - 48) * 10) + (b - 48));
            goto _slop_post;
        } else {
            _retval = -1;
            goto _slop_post;
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval >= -1) && (_retval <= 99))), "(and (>= $result -1) (<= $result 99))");
    return _retval;
}

int64_t snarl_literal_order_days_in_month(int64_t year, int64_t month) {
    int64_t _retval = {0};
    if (month == 2) {
        if (((year % 4) == 0) && (((year % 100) != 0) || ((year % 400) == 0))) {
            _retval = 29;
            goto _slop_post;
        } else {
            _retval = 28;
            goto _slop_post;
        }
    } else if (((month == 4)) || ((month == 6)) || ((month == 9)) || ((month == 11))) {
        _retval = 30;
        goto _slop_post;
    } else {
        _retval = 31;
        goto _slop_post;
    }
    _slop_post: ;
    SLOP_POST((((_retval >= 28) && (_retval <= 31))), "(and (>= $result 28) (<= $result 31))");
    return _retval;
}

int64_t snarl_literal_order_days_from_civil(int64_t year, int64_t month, int64_t day) {
    SLOP_PRE((((month >= 1) && (month <= 12))), "(and (>= month 1) (<= month 12))");
    {
        __auto_type y = (((month <= 2)) ? (year - 1) : year);
        {
            __auto_type era = ((((y >= 0)) ? y : (y - 399)) / 400);
            {
                __auto_type yoe = (y - (era * 400));
                __auto_type mp = (((month > 2)) ? (month - 3) : (month + 9));
                {
                    __auto_type doy = ((((153 * mp) + 2) / 5) + (day - 1));
                    return ((((era * 146097) + ((((yoe * 365) + (yoe / 4)) - (yoe / 100)) + doy)) - 719468) + 0);
                }
            }
        }
    }
}

snarl_literal_order_Instant snarl_literal_order_invalid_instant(void) {
    snarl_literal_order_Instant _retval = {0};
    _retval = ((snarl_literal_order_Instant){.valid = 0, .placed = 0, .seconds = 0, .fraction = 0.0, .zoned = 0});
    goto _slop_post;
    _slop_post: ;
    SLOP_POST((!(_retval.valid)), "(not (. $result valid))");
    return _retval;
}

snarl_literal_order_ClockTime snarl_literal_order_parse_clock_time(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    {
        __auto_type hour = snarl_literal_order_two_digits(s, i);
        __auto_type minute = snarl_literal_order_two_digits(s, (i + 3));
        __auto_type second = snarl_literal_order_two_digits(s, (i + 6));
        int64_t j = (i + 8);
        double fraction = 0.0;
        double scale = 0.1;
        uint8_t fraction_nonzero = 0;
        uint8_t ok = 1;
        if (((std_strlib_char_at(s, SLOP_RANGE(int64_t, (i + 2), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:404:30")) != 58)) || ((std_strlib_char_at(s, SLOP_RANGE(int64_t, (i + 5), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:405:30")) != 58)) || ((hour < 0)) || ((hour > 24)) || ((minute < 0)) || ((minute > 59)) || ((second < 0)) || ((second > 59))) {
            ok = 0;
        }
        if (ok && (std_strlib_char_at(s, SLOP_RANGE(int64_t, j, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:410:36")) == 46)) {
            j = (j + 1);
            if (!(snarl_literal_order_digit_at(s, j))) {
                ok = 0;
            }
            while (snarl_literal_order_digit_at(s, j)) {
                if (std_strlib_char_at(s, SLOP_RANGE(int64_t, j, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:414:32")) != 48) {
                    fraction_nonzero = 1;
                }
                fraction = (fraction + (scale * ((double)((std_strlib_char_at(s, SLOP_RANGE(int64_t, j, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:415:73")) - 48)))));
                scale = (scale / 10.0);
                j = (j + 1);
            }
        }
        if ((hour == 24) && (((minute != 0)) || ((second != 0)) || (fraction_nonzero))) {
            ok = 0;
        }
        return ((snarl_literal_order_ClockTime){.valid = ok, .next = j, .seconds = ((hour * 3600) + ((minute * 60) + second)), .fraction = fraction});
    }
}

snarl_literal_order_ZoneOffset snarl_literal_order_parse_zone(slop_string s, int64_t i) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    {
        __auto_type len = string_len(s);
        __auto_type c = std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:432:25"));
        if (i == len) {
            return ((snarl_literal_order_ZoneOffset){.valid = 1, .zoned = 0, .offset = 0});
        } else if (c == 90) {
            return ((snarl_literal_order_ZoneOffset){.valid = ((i + 1) == len), .zoned = 1, .offset = 0});
        } else if ((c == 43) || (c == 45)) {
            {
                __auto_type oh = snarl_literal_order_two_digits(s, (i + 1));
                __auto_type om = snarl_literal_order_two_digits(s, (i + 4));
                return ((snarl_literal_order_ZoneOffset){.valid = ((((i + 6) == len)) && ((std_strlib_char_at(s, SLOP_RANGE(int64_t, (i + 3), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:442:39")) == 58)) && ((oh >= 0)) && ((oh <= 14)) && ((om >= 0)) && ((om <= 59)) && (((oh < 14) || (om == 0)))), .zoned = 1, .offset = (((oh * 3600) + (om * 60)) * (((c == 45)) ? -1 : 1))});
            }
        } else {
            return ((snarl_literal_order_ZoneOffset){.valid = 0, .zoned = 0, .offset = 0});
        }
    }
}

int64_t snarl_literal_order_year_end(slop_string s) {
    int64_t _retval = {0};
    {
        __auto_type start = (((std_strlib_char_at(s, 0) == 45)) ? 1 : 0);
        {
            __auto_type digits = (snarl_literal_order_digits_end(s, start) - start);
            if ((digits < 4) || ((digits > 4) && (std_strlib_char_at(s, SLOP_RANGE(int64_t, start, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:462:63")) == 48))) {
                _retval = -1;
                goto _slop_post;
            } else {
                _retval = (start + digits);
                goto _slop_post;
            }
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval == -1) || (_retval >= 4))), "(or (== $result -1) (>= $result 4))");
    return _retval;
}

snarl_literal_order_Instant snarl_literal_order_parse_instant(slop_string s, uint8_t with_time) {
    snarl_literal_order_Instant _retval = {0};
    {
        __auto_type negative = (std_strlib_char_at(s, 0) == 45);
        __auto_type year_stop = snarl_literal_order_year_end(s);
        int64_t i = 0;
        int64_t year = 0;
        int64_t leap_cycle_year = 0;
        int64_t day_seconds = 0;
        double fraction = 0.0;
        uint8_t zoned = 0;
        int64_t offset = 0;
        uint8_t ok = 1;
        if (negative) {
            i = 1;
        }
        {
            __auto_type countable = ((year_stop - i) <= 9);
            if (year_stop < 0) {
                ok = 0;
            }
            while (ok && (i < year_stop)) {
                if (countable) {
                    year = ((year * 10) + (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:487:67")) - 48));
                }
                leap_cycle_year = (((leap_cycle_year * 10) + (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:488:76")) - 48)) % 400);
                i = (i + 1);
            }
            if (negative) {
                year = (0 - year);
            }
            {
                __auto_type month = snarl_literal_order_two_digits(s, (i + 1));
                __auto_type day = snarl_literal_order_two_digits(s, (i + 4));
                if (((std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:494:34")) != 45)) || ((std_strlib_char_at(s, SLOP_RANGE(int64_t, (i + 3), 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:495:34")) != 45)) || ((month < 1)) || ((month > 12)) || ((day < 1))) {
                    ok = 0;
                }
                if (ok) {
                    if (day > snarl_literal_order_days_in_month(leap_cycle_year, month)) {
                        ok = 0;
                    }
                }
                i = (i + 6);
                if (ok && with_time) {
                    {
                        __auto_type clock = snarl_literal_order_parse_clock_time(s, (i + 1));
                        if ((std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:504:40")) != 84) || !(clock.valid)) {
                            ok = 0;
                        }
                        day_seconds = clock.seconds;
                        fraction = clock.fraction;
                        i = clock.next;
                    }
                }
                if (ok) {
                    {
                        __auto_type zone = snarl_literal_order_parse_zone(s, i);
                        if (!(zone.valid)) {
                            ok = 0;
                        }
                        zoned = zone.zoned;
                        offset = zone.offset;
                    }
                }
                if (!(ok)) {
                    _retval = snarl_literal_order_invalid_instant();
                    goto _slop_post;
                } else if (!(countable)) {
                    _retval = ((snarl_literal_order_Instant){.valid = 1, .placed = 0, .seconds = 0, .fraction = 0.0, .zoned = zoned});
                    goto _slop_post;
                } else {
                    _retval = ((snarl_literal_order_Instant){.valid = 1, .placed = 1, .seconds = (((snarl_literal_order_days_from_civil(year, month, day) * 86400) + day_seconds) - offset), .fraction = fraction, .zoned = zoned});
                    goto _slop_post;
                }
            }
        }
    }
    _slop_post: ;
    SLOP_POST(((_retval.valid || !(_retval.placed))), "(or (. $result valid) (not (. $result placed)))");
    return _retval;
}

snarl_literal_order_Instant snarl_literal_order_parse_date_time(slop_string s, slop_string dt) {
    {
        __auto_type t = snarl_literal_order_parse_instant(s, 1);
        if (string_eq(dt, slop_rdf_vocab_XSD_DATE_TIME_STAMP) && !(t.zoned)) {
            return snarl_literal_order_invalid_instant();
        } else {
            return t;
        }
    }
}

uint8_t snarl_literal_order_time_lexical_valid(slop_string s) {
    {
        __auto_type clock = snarl_literal_order_parse_clock_time(s, 0);
        return (clock.valid && snarl_literal_order_parse_zone(s, clock.next).valid);
    }
}

uint8_t snarl_literal_order_gregorian_lexical_valid(slop_string s, slop_string dt) {
    {
        __auto_type dashes = ((std_strlib_char_at(s, 0) == 45) && (std_strlib_char_at(s, 1) == 45));
        if (string_eq(dt, slop_rdf_vocab_XSD_G_YEAR)) {
            {
                __auto_type end = snarl_literal_order_year_end(s);
                return ((end >= 0) && snarl_literal_order_parse_zone(s, end).valid);
            }
        } else if (string_eq(dt, slop_rdf_vocab_XSD_G_YEAR_MONTH)) {
            {
                __auto_type end = snarl_literal_order_year_end(s);
                return (((end >= 0)) && ((std_strlib_char_at(s, SLOP_RANGE(int64_t, end, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:569:33")) == 45)) && ((snarl_literal_order_two_digits(s, (end + 1)) >= 1)) && ((snarl_literal_order_two_digits(s, (end + 1)) <= 12)) && (snarl_literal_order_parse_zone(s, (end + 3)).valid));
            }
        } else if (string_eq(dt, slop_rdf_vocab_XSD_G_MONTH)) {
            return ((dashes) && ((snarl_literal_order_two_digits(s, 2) >= 1)) && ((snarl_literal_order_two_digits(s, 2) <= 12)) && (snarl_literal_order_parse_zone(s, 4).valid));
        } else if (string_eq(dt, slop_rdf_vocab_XSD_G_MONTH_DAY)) {
            return ((dashes) && ((snarl_literal_order_two_digits(s, 2) >= 1)) && ((snarl_literal_order_two_digits(s, 2) <= 12)) && ((std_strlib_char_at(s, 4) == 45)) && ((snarl_literal_order_two_digits(s, 5) >= 1)) && ((snarl_literal_order_two_digits(s, 5) <= snarl_literal_order_days_in_month(2000, snarl_literal_order_two_digits(s, 2)))) && (snarl_literal_order_parse_zone(s, 7).valid));
        } else if (string_eq(dt, slop_rdf_vocab_XSD_G_DAY)) {
            return ((dashes) && ((std_strlib_char_at(s, 2) == 45)) && ((snarl_literal_order_two_digits(s, 3) >= 1)) && ((snarl_literal_order_two_digits(s, 3) <= 31)) && (snarl_literal_order_parse_zone(s, 5).valid));
        } else {
            return 0;
        }
    }
}

int64_t snarl_literal_order_duration_stage(slop_string s, int64_t i, uint8_t in_time) {
    SLOP_PRE(((i >= 0)), "(>= i 0)");
    int64_t _retval = {0};
    {
        __auto_type c = std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:598:25"));
        if (in_time) {
            if (c == 72) {
                _retval = 4;
                goto _slop_post;
            } else if (c == 77) {
                _retval = 5;
                goto _slop_post;
            } else if (c == 83) {
                _retval = 6;
                goto _slop_post;
            } else {
                _retval = 0;
                goto _slop_post;
            }
        } else {
            if (c == 89) {
                _retval = 1;
                goto _slop_post;
            } else if (c == 77) {
                _retval = 2;
                goto _slop_post;
            } else if (c == 68) {
                _retval = 3;
                goto _slop_post;
            } else {
                _retval = 0;
                goto _slop_post;
            }
        }
    }
    _slop_post: ;
    SLOP_POST((((_retval >= 0) && (_retval <= 6))), "(and (>= $result 0) (<= $result 6))");
    return _retval;
}

uint8_t snarl_literal_order_duration_lexical_valid(slop_string s, uint8_t year_month, uint8_t day_time) {
    {
        __auto_type len = string_len(s);
        int64_t i = (((std_strlib_char_at(s, 0) == 45)) ? 1 : 0);
        int64_t stage = 0;
        uint8_t in_time = 0;
        int64_t parts = 0;
        uint8_t ok = 1;
        if (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:629:26")) == 80) {
            i = (i + 1);
        } else {
            ok = 0;
        }
        while (ok && (i < len)) {
            if (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:631:28")) == 84) {
                if (in_time || ((i + 1) == len)) {
                    ok = 0;
                } else {
                    in_time = 1;
                    stage = 3;
                    i = (i + 1);
                }
            } else {
                {
                    __auto_type whole_end = snarl_literal_order_digits_end(s, i);
                    {
                        __auto_type fraction = (std_strlib_char_at(s, SLOP_RANGE(int64_t, whole_end, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:640:44")) == 46);
                        {
                            __auto_type end = ((fraction) ? snarl_literal_order_digits_end(s, (whole_end + 1)) : whole_end);
                            {
                                __auto_type next_stage = snarl_literal_order_duration_stage(s, end, in_time);
                                if (((whole_end == i)) || ((next_stage <= stage)) || ((fraction && ((next_stage != 6) || (end == (whole_end + 1))))) || ((!(year_month) && (next_stage <= 2))) || ((!(day_time) && (next_stage >= 3)))) {
                                    ok = 0;
                                }
                                stage = next_stage;
                                parts = (parts + 1);
                                i = (end + 1);
                            }
                        }
                    }
                }
            }
        }
        return (ok && (parts > 0));
    }
}

uint8_t snarl_literal_order_hex_binary_lexical_valid(slop_string s) {
    {
        __auto_type len = string_len(s);
        int64_t i = 0;
        uint8_t ok = 1;
        while (ok && (i < len)) {
            if (!(snarl_literal_order_byte_in(s, i, SLOP_STR("0123456789abcdefABCDEF")))) {
                ok = 0;
            }
            i = (i + 1);
        }
        return (ok && ((len % 2) == 0));
    }
}

uint8_t snarl_literal_order_base64_binary_lexical_valid(slop_string s) {
    {
        __auto_type len = string_len(s);
        int64_t i = 0;
        int64_t chars = 0;
        int64_t pads = 0;
        int64_t last = 0;
        uint8_t after_space = 1;
        uint8_t ok = 1;
        while (ok && (i < len)) {
            if (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:707:27")) == 32) {
                if (after_space) {
                    ok = 0;
                }
                after_space = 1;
            } else if (std_strlib_char_at(s, SLOP_RANGE(int64_t, i, 1, 0, 0, 0, "(Int 0 ..) at literal-order.slop:710:27")) == 61) {
                pads = (pads + 1);
                after_space = 0;
            } else if (snarl_literal_order_byte_in(s, i, SLOP_STR("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"))) {
                if (pads > 0) {
                    ok = 0;
                }
                chars = (chars + 1);
                last = i;
                after_space = 0;
            } else {
                ok = 0;
            }
            i = (i + 1);
        }
        return ((ok) && (((len == 0) || !(after_space))) && ((((chars + pads) % 4) == 0)) && (((pads == 0) ? 1 : ((pads == 1) ? snarl_literal_order_byte_in(s, last, SLOP_STR("AEIMQUYcgkosw048")) : ((pads == 2) ? snarl_literal_order_byte_in(s, last, SLOP_STR("AQgw")) : 0)))));
    }
}

uint8_t snarl_literal_order_lexical_form_is_valid(slop_string lexical, slop_string datatype_iri) {
    if (string_eq(datatype_iri, slop_rdf_vocab_XSD_STRING)) {
        return 1;
    } else if (snarl_literal_order_datatype_is_integer(datatype_iri)) {
        return snarl_literal_order_integer_type_lexical_valid(lexical, datatype_iri);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_DECIMAL)) {
        return snarl_literal_order_decimal_lexical_valid(lexical);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_FLOAT) || string_eq(datatype_iri, slop_rdf_vocab_XSD_DOUBLE)) {
        return snarl_literal_order_float_lexical_valid(lexical);
    } else if (snarl_literal_order_datatype_is_date_time(datatype_iri)) {
        return snarl_literal_order_parse_date_time(lexical, datatype_iri).valid;
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_DATE)) {
        return snarl_literal_order_parse_instant(lexical, 0).valid;
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_TIME)) {
        return snarl_literal_order_time_lexical_valid(lexical);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_DURATION)) {
        return snarl_literal_order_duration_lexical_valid(lexical, 1, 1);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_YEAR_MONTH_DURATION)) {
        return snarl_literal_order_duration_lexical_valid(lexical, 1, 0);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_DAY_TIME_DURATION)) {
        return snarl_literal_order_duration_lexical_valid(lexical, 0, 1);
    } else if (snarl_literal_order_datatype_is_gregorian(datatype_iri)) {
        return snarl_literal_order_gregorian_lexical_valid(lexical, datatype_iri);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_HEX_BINARY)) {
        return snarl_literal_order_hex_binary_lexical_valid(lexical);
    } else if (string_eq(datatype_iri, slop_rdf_vocab_XSD_BASE64_BINARY)) {
        return snarl_literal_order_base64_binary_lexical_valid(lexical);
    } else {
        return xsd_validate_lexical(lexical, datatype_iri);
    }
}

slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_ints(int64_t a, int64_t b) {
    if (a < b) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_less;
    } else {
        if (a > b) {
            return slop_rdf_xsd_XsdCompareResult_xsd_compare_greater;
        } else {
            return slop_rdf_xsd_XsdCompareResult_xsd_compare_equal;
        }
    }
}

slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_floats(double a, double b) {
    if (a < b) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_less;
    } else if (a > b) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_greater;
    } else if (a == b) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_equal;
    } else {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
    }
}

slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_instants(snarl_literal_order_Instant a, snarl_literal_order_Instant b) {
    if (!(a.placed) || !(b.placed)) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
    } else if (a.zoned == b.zoned) {
        if (a.seconds == b.seconds) {
            return snarl_literal_order_order_floats(a.fraction, b.fraction);
        } else {
            return snarl_literal_order_order_ints(a.seconds, b.seconds);
        }
    } else if ((a.seconds + 50400) < b.seconds) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_less;
    } else if ((a.seconds - 50400) > b.seconds) {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_greater;
    } else {
        return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
    }
}

slop_rdf_xsd_XsdCompareResult snarl_literal_order_order_numerics(slop_string lex_a, slop_string dt_a, slop_string lex_b, slop_string dt_b) {
    if (snarl_literal_order_datatype_is_integer(dt_a) && snarl_literal_order_datatype_is_integer(dt_b)) {
        return snarl_literal_order_order_ints(snarl_literal_order_integer_order(lex_a, lex_b), 0);
    } else {
        __auto_type _mv_244 = std_strlib_parse_float(lex_a);
        if (_mv_244.is_ok) {
            __auto_type a = _mv_244.data.ok;
            __auto_type _mv_245 = std_strlib_parse_float(lex_b);
            if (_mv_245.is_ok) {
                __auto_type b = _mv_245.data.ok;
                return snarl_literal_order_order_floats(a, b);
            } else if (!_mv_245.is_ok) {
                __auto_type _ = _mv_245.data.err;
                return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
            }
            SLOP_UNREACHABLE();
        } else if (!_mv_244.is_ok) {
            __auto_type _ = _mv_244.data.err;
            return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
        }
        SLOP_UNREACHABLE();
    }
}

slop_string snarl_literal_order_literal_datatype(slop_rdf_rdf_Literal lit) {
    __auto_type _mv_246 = lit.lang;
    if (_mv_246.has_value) {
        __auto_type _ = _mv_246.value;
        return SLOP_STR("");
    } else if (!_mv_246.has_value) {
        __auto_type _mv_247 = lit.datatype;
        if (_mv_247.has_value) {
            __auto_type d = _mv_247.value;
            return d;
        } else if (!_mv_247.has_value) {
            return slop_rdf_vocab_XSD_STRING;
        }
        SLOP_UNREACHABLE();
    }
    SLOP_UNREACHABLE();
}

slop_rdf_xsd_XsdCompareResult snarl_literal_compare(slop_arena* arena, slop_rdf_rdf_Term a, slop_rdf_rdf_Term b) {
    __auto_type _mv_248 = a;
    switch (_mv_248.tag) {
        case slop_rdf_rdf_Term_term_literal:
        {
            __auto_type lit_a = _mv_248.data.term_literal;
            __auto_type _mv_249 = b;
            switch (_mv_249.tag) {
                case slop_rdf_rdf_Term_term_literal:
                {
                    __auto_type lit_b = _mv_249.data.term_literal;
                    {
                        __auto_type dt_a = snarl_literal_order_literal_datatype(lit_a);
                        __auto_type dt_b = snarl_literal_order_literal_datatype(lit_b);
                        __auto_type lex_a = lit_a.value;
                        __auto_type lex_b = lit_b.value;
                        if ((string_len(dt_a) == 0) || (string_len(dt_b) == 0)) {
                            return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
                        } else if (snarl_literal_order_datatype_is_numeric(dt_a) && snarl_literal_order_datatype_is_numeric(dt_b)) {
                            if (snarl_literal_order_lexical_form_is_valid(lex_a, dt_a) && snarl_literal_order_lexical_form_is_valid(lex_b, dt_b)) {
                                return snarl_literal_order_order_numerics(lex_a, dt_a, lex_b, dt_b);
                            } else {
                                return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
                            }
                        } else if (snarl_literal_order_datatype_is_date_time(dt_a) && snarl_literal_order_datatype_is_date_time(dt_b)) {
                            return snarl_literal_order_order_instants(snarl_literal_order_parse_date_time(lex_a, dt_a), snarl_literal_order_parse_date_time(lex_b, dt_b));
                        } else if (string_eq(dt_a, slop_rdf_vocab_XSD_DATE) && string_eq(dt_b, slop_rdf_vocab_XSD_DATE)) {
                            return snarl_literal_order_order_instants(snarl_literal_order_parse_instant(lex_a, 0), snarl_literal_order_parse_instant(lex_b, 0));
                        } else if (string_eq(dt_a, slop_rdf_vocab_XSD_STRING) && string_eq(dt_b, slop_rdf_vocab_XSD_STRING)) {
                            return snarl_literal_order_order_ints(std_strlib_compare(lex_a, lex_b), 0);
                        } else {
                            return xsd_compare(arena, a, b);
                        }
                    }
                }
                default: {
                    return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
                }
            }
        }
        default: {
            return slop_rdf_xsd_XsdCompareResult_xsd_compare_incomparable;
        }
    }
}

