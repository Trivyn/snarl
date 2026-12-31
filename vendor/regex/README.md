# vendor/regex — the sh:pattern regex engine

Hand-written and vendored C, **not generated** (unlike `csrc/`). It gives
`sh:pattern` one regular expression engine on every platform, so none needs
a system `<regex.h>`: Windows has none, under MinGW or clang-cl, and the
glibc and macOS engines matched differently. The engine is a POSIX extended
one, changed to read XPath's syntax where the two differ (see "XPath
syntax" below), since XPath's is what SHACL specifies for `sh:pattern`.

`src/constraints/string.slop` calls it through `ffi "snarl_regex.h"`. The
Makefile compiles it into the CLI, the tests and `libsnarl.a`;
`make crate-vendor` copies it to `rust/csrc/regex/` for the crate's `build.rs`.

This is a stopgap until SLOP's std grows a regex module.

## Files

| File | Origin |
|------|--------|
| `snarl_regex.h`, `snarl_regex.c` | snarl: `snarl_regex_match` and `snarl_regex_match_flags` (`SNARL_REGEX_ICASE` for `sh:flags "i"`, `SNARL_REGEX_DOTALL` for `"s"`), the entry points; a pattern that does not compile returns its negated `REG_*` code |
| `regcomp.c`, `regexec.c`, `tre-mem.c`, `tre.h` | musl v1.2.5 `src/regex/` (TRE) |
| `tre_regex.h` | musl v1.2.5 `include/regex.h`, adapted |
| `COPYRIGHT` | musl v1.2.5 `COPYRIGHT` |

Upstream: <https://git.musl-libc.org/cgit/musl/tree/src/regex?h=v1.2.5>.
musl is MIT-licensed; its regex code derives from Ville Laurikari's TRE
(2-clause BSD, notice kept in each file). Both are compatible with snarl's
Apache-2.0.

## Local changes to the musl files

Each is marked with a `snarl:` comment.

- **Names.** `tre_regex.h` renames `regcomp`/`regexec`/`regfree` and
  `regex_t`/`regmatch_t`/`regoff_t` to `snarl_` names, and `tre.h` renames the
  `__tre_mem_*` internals to `snarl_tre_mem_*`, so nothing collides with the
  system's or musl's own regex at link time. `regoff_t` is `ptrdiff_t`, and
  `<features.h>`/`<bits/alltypes.h>` are replaced by `<stddef.h>`. musl's
  `hidden` visibility macro is defined empty.
- **UTF-8, not the locale.** `mbtowc` is replaced by `tre_mbtowc`, a UTF-8
  decoder in `tre.h`. Matching no longer depends on the C locale (glibc's C
  locale rejects every byte >= 0x80, so non-ASCII input never matched) and is
  on code points, as SHACL's XPath regex is. A byte that does not start
  well-formed UTF-8 decodes as itself, so nothing fails to decode.
- **32-bit characters.** `tre_char_t` and `tre_cint_t` are `int32_t` instead
  of `wchar_t`/`wint_t`, which are 16 bits on Windows and would truncate code
  points above U+FFFF. The `tre_is*`/`tre_to*` class and case helpers pass a
  code point to the C library only where `wint_t` can hold it; above that it
  is in no class and has no case mapping.
- **`ALIGN`** computes through `uintptr_t` instead of `long`, which is 32 bits
  on 64-bit Windows.
- **`CHARCLASS_NAME_MAX` and `RE_DUP_MAX`** (POSIX `<limits.h>`, missing on
  MinGW and MSVC) are defined in `tre.h` at musl's values, 14 and 255, on
  every platform.
- **Non-capturing groups.** `tre_parse` (`regcomp.c`) skips `?:` after an
  ERE `(`, so XPath's `(?:...)`, which sh:pattern allows, compiles as an
  ordinary group. Matching uses `REG_NOSUB` and ERE has no backreferences,
  so the group's capture number is never seen. Before, `(?` was
  `REG_BADRPT`, so no pattern that compiled changes meaning.
- **XPath syntax** (snarl #14), all in `regcomp.c`'s parser and only in
  extended (ERE) mode, which is the only one snarl uses. The matcher is
  untouched.
  - *Escapes inside a bracket expression* (`parse_bracket_terms`). POSIX has
    none, so `[\d]` was a backslash or a `d`. A single-character escape
    (`\]`, `\-`, `\\`, `\n`) is that character, also as an end of a range
    (`bracket_char`); `\d \D \w \W \s \S \i \I \c \C` add their set
    (`add_class_escape`). `\D` and `\W` are a literal with a negated class,
    which only a matching list can hold: `[^\D]` is `REG_ENEGCLASS`.
    `parse_bracket` therefore gives the shared negated classes only to the
    literals of a non-matching list. Two consequences are handled there:
    a non-matching list can now exclude every character (`[^\s\S]`), which
    left no node and crashed, and becomes a literal that matches nothing;
    and a class escape repeated in one bracket expression is added once
    (`struct neg`'s `escapes`), since each adds up to 18 ranges and the
    automaton grows with the square of them.
  - *`\i` and `\c`*, XML's NameStartChar and NameChar (XML 1.0, fifth
    edition), as range tables; `\s` is exactly space, tab, newline and
    return, from a table too, not the C library's `isspace`. `\d` and `\w`
    still are the C library's classes. The `tre_macros` table expands each
    of the ten to a bracket expression holding itself, so the sets are
    defined once.
  - *Escapes outside brackets* (`parse_atom`, `xpath_single_escape`). XPath's
    single-character escapes, and as an extension a backslash before any
    other ASCII character that is neither a letter nor a digit (except `<`
    and `>`), which no dialect reads differently. Everything else is an
    error: an unknown escape used to match the bare character (`\i` matched
    "i"), and musl's extensions `\b \B \< \> \xHH` are not XPath. `\1`
    to `\9` is `REG_EBACKREF` and `\p`, `\P` is `REG_ECATEGORY`.
  - *Reluctant quantifiers* (`tre_parse`). The `?` of `a+?` or `a{2,3}?` is
    dropped: only match or no match is reported, which reluctance cannot
    change. It used to be a second quantifier, `(a+)?`. Any other
    quantifier directly on a quantifier is `REG_BADRPT` (musl accepted
    `a++` as `(a+)+`; elsewhere it is possessive).
  - *The dot* (`parse_atom`) matches neither `\n` nor `\r` unless the new
    compile flag `REG_DOTALL` is given (`tre_regex.h`).
  - *Refused by name.* `(?` other than `(?:` is `REG_EGROUP`; `-[` inside a
    bracket expression, XPath's class subtraction, is `REG_ESUBTRACT`,
    after a range or an escape and after a single character alike (where
    POSIX reads a range ending at `[`); a
    `)` that closes no group is `REG_EPAREN` (POSIX leaves it undefined and
    musl matched a literal). The five new codes, 14 to 18, are in
    `tre_regex.h`.

  Still POSIX, deliberately: `[[:alpha:]]` and the other named classes, and
  `]` as a literal when first in a bracket expression.
- `regerror.c` is not vendored: snarl names the `REG_*` code itself
  (`regcomp-error-name` in `string.slop`) when it rejects a pattern.

Character classes (`[[:alpha:]]` and so on) still come from the C library's
`isw*` functions, so outside ASCII they follow the C locale.

To update, diff a newer musl `src/regex/` against these files and carry the
`snarl:` changes over.
