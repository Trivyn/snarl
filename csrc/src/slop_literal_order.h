#ifndef SLOP_literal_order_H
#define SLOP_literal_order_H

#include "../runtime/slop_runtime.h"
#ifndef SLOP_RUNTIME_ABI
#error "this module was generated for SLOP runtime ABI 2026-1 (SLOP_RUNTIME_ABI 202601), but slop_runtime.h predates runtime ABI versioning: use the slop_runtime.h of the SLOP release that generated this code"
#elif SLOP_RUNTIME_ABI != 202601
#error "this module was generated for SLOP runtime ABI 2026-1 (SLOP_RUNTIME_ABI 202601), which this slop_runtime.h does not provide (SLOP_RUNTIME_ABI differs): regenerate the C with the SLOP release that matches the runtime, or use the slop_runtime.h of the release that generated it"
#endif
#include <stdint.h>
#include <stdbool.h>
#include "slop_rdf.h"
#include "slop_strlib.h"
#include "slop_vocab.h"
#include "slop_xsd.h"

typedef struct snarl_literal_order_Instant snarl_literal_order_Instant;
typedef struct snarl_literal_order_ClockTime snarl_literal_order_ClockTime;
typedef struct snarl_literal_order_ZoneOffset snarl_literal_order_ZoneOffset;

struct snarl_literal_order_Instant {
    uint8_t valid;
    uint8_t placed;
    int64_t seconds;
    double fraction;
    uint8_t zoned;
};
typedef struct snarl_literal_order_Instant snarl_literal_order_Instant;

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_INSTANT_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_INSTANT_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_Instant, slop_option_snarl_literal_order_Instant)
#endif

struct snarl_literal_order_ClockTime {
    uint8_t valid;
    int64_t next;
    int64_t seconds;
    double fraction;
};
typedef struct snarl_literal_order_ClockTime snarl_literal_order_ClockTime;

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_CLOCKTIME_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_CLOCKTIME_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_ClockTime, slop_option_snarl_literal_order_ClockTime)
#endif

struct snarl_literal_order_ZoneOffset {
    uint8_t valid;
    uint8_t zoned;
    int64_t offset;
};
typedef struct snarl_literal_order_ZoneOffset snarl_literal_order_ZoneOffset;

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_ZONEOFFSET_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_ZONEOFFSET_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_ZoneOffset, slop_option_snarl_literal_order_ZoneOffset)
#endif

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

/* Function name aliases for C interop */
#define snarl_literal_order_literal_compare snarl_literal_compare

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_INSTANT_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_INSTANT_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_Instant, slop_option_snarl_literal_order_Instant)
#endif

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_CLOCKTIME_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_CLOCKTIME_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_ClockTime, slop_option_snarl_literal_order_ClockTime)
#endif

#ifndef SLOP_OPTION_SNARL_LITERAL_ORDER_ZONEOFFSET_DEFINED
#define SLOP_OPTION_SNARL_LITERAL_ORDER_ZONEOFFSET_DEFINED
SLOP_OPTION_DEFINE(snarl_literal_order_ZoneOffset, slop_option_snarl_literal_order_ZoneOffset)
#endif


#endif
