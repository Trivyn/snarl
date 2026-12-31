# Changelog

Releases before 0.8.1 are described on the
[GitHub releases page](https://github.com/Trivyn/snarl/releases).

## 0.8.4

### Fixed

- **`sh:pattern` read XPath syntax as POSIX and matched the wrong thing**
  ([#14](https://github.com/Trivyn/snarl/issues/14)). SHACL specifies XPath
  regular expressions; the vendored engine is a POSIX one, and where the two
  differ it gave an answer without complaint. Now read as XPath:
  - **Escapes inside a class.** `[\d]`, `[\w-]` and `[\s]` were a backslash
    or the letter, so `"2024"` failed `^[\d]+$`. `\d \D \w \W \s \S \i \I
    \c \C` and the single-character escapes (`\]`, `\-`, `\\`, `\n`, …)
    now work there.
  - **`\i` and `\c`**, the first and the later characters of an XML name,
    matched the letters `i` and `c`.
  - **Reluctant quantifiers.** `a+?` was read as `(a+)?`, so `^a+?$` matched
    the empty string. The `?` changes nothing about whether a value matches
    and is now ignored.
  - **Back-references.** `^(a)\1$` matched `"a1"`. They are not implemented,
    and now say so (see below).

### Changed

- **The dot matches neither a newline nor a carriage return** unless
  `sh:flags` has `s`, as in XPath. It used to match both always, so `s` had
  no effect.
- **`\s` is space, tab, newline and carriage return**, as in XPath. It used
  to include form feed and vertical tab.
- **A pattern in another dialect's syntax is an error (exit 2)**, where it
  used to be accepted and often matched as something else:
  - a backslash escape XPath does not have: `\b`, `\B`, `\<`, `\>`,
    `\xHH`, `\f`, `\a` and `\e` (which the engine had as extensions), and
    `\A`, `\z`, `\v`, `\0` and every other escaped letter or digit (which
    matched the bare character). A backslash before punctuation, such as
    `\/` or `\@`, is still that character;
  - a quantifier directly on a quantifier other than the reluctant `?`:
    `a++`, `a**`, `a{2}{3}`. Write `(a+)+` if that is meant;
  - a `)` that closes no group.
- **Unsupported XPath syntax is named in the error.** `\p{...}`, class
  subtraction (`[a-z-[aeiou]]`) and `(?i)`-style groups each have their own
  message in place of an unrelated `REG_BADBR`, `REG_ERANGE` or
  `REG_BADRPT`, and a back-reference, which was no error at all, has one
  too.

### Known limits

- Not implemented: `\p{...}` and `\P{...}`, back-references, character
  class subtraction, `\D` or `\W` inside a negated class (`[^\D]`; write
  `\d`), the flags `m`, `x` and `q`, and repeat counts above 255. Each is
  an error, never a wrong answer.
- `\d` and `\w` are the C library's digits and letters-or-digits, plus `_`
  for `\w`: ASCII in the default locale. XPath defines both over all of
  Unicode, and its `\w` leaves out `_` and takes in symbols such as `+`.
  Matching with `sh:flags "i"` folds case through the C library likewise.
- Inside a class, a hyphen after a class escape or after a range
  (`[\w-.]`, `[a-c-e]`) is an error (`REG_ERANGE`). Put the hyphen first or
  last, or escape it.
- POSIX's `[[:alpha:]]` classes are still accepted, though XPath has none.

## 0.8.3

### Fixed

- **`sh:datatype` accepted ill-formed lexical forms** ([#21](https://github.com/Trivyn/snarl/issues/21)).
  `"32:99:00"^^xsd:time` and `"nonsense"^^xsd:duration` conformed, because
  only the numeric types, `xsd:boolean`, `xsd:dateTime` and `xsd:date` were
  checked at all. The numeric check was loose too: it accepted any string
  that starts with a number, so `"1e"^^xsd:double`, `"4 2"^^xsd:integer`,
  `"0x10"^^xsd:double`, `"inf"^^xsd:double` and `"1e5"^^xsd:decimal` all
  conformed.

  A lexical form is now checked against its datatype's XSD grammar, whole:
  - `xsd:time`, `xsd:duration`, `xsd:yearMonthDuration` and
    `xsd:dayTimeDuration`;
  - `xsd:gYear`, `xsd:gYearMonth`, `xsd:gMonth`, `xsd:gMonthDay`, `xsd:gDay`,
    `xsd:hexBinary` and `xsd:base64Binary`;
  - `xsd:integer` and its derived types by digits, so a value of any length
    is checked against the type's range (`"18446744073709551616"^^xsd:unsignedLong`
    is out of range, a 30-digit `xsd:integer` is fine);
  - `xsd:decimal` without an exponent or special value; `xsd:float` and
    `xsd:double` with `INF`, `+INF`, `-INF` and `NaN` spelled exactly so;
  - `xsd:dateTime` and `xsd:date` as before, with two corrections: a year of
    more than four digits may not start with a zero, and a year of more than
    nine digits is no longer ill-formed.

  Datatypes outside this list are still matched by IRI only.

- **Integers past 64 bits ordered as equal.** `sh:minInclusive` and the other
  ordering constraints read integers into 64 bits, so every larger value was
  the same number: `sh:maxInclusive 99999999999999999999` accepted
  100000000000000000000, and the upper half of `xsd:unsignedLong` was one
  value. Integers now order by their digits, at any size.
- **`snarl -o` and `--emit-inferred` used memory quadratic in the output.**
  A run that wrote a report of 500 results took 3 GB and one of 2000 took
  33 GB. The CLI now writes through slop-rdf's streaming serializer, and the
  run with 2000 results takes 95 MB, 40 MB of it for validation. The output
  is the same apart from one blank line at the end, now gone. The cause is
  in slop-rdf's `serialize-ttl-file`
  ([slop-rdf#16](https://github.com/slop-lang/slop-rdf/issues/16)); the
  library API (`report-to-graph`, `report-to-string`) was not affected.
  `make emit-test` guards it.
- **`sh:lessThanOrEquals` passed values that cannot be compared.** A string
  against a number, or an ill-formed literal against anything, satisfied the
  constraint. SHACL 4.5.4 makes that a result, as `sh:lessThan` already did.
- **An `xsd:dateTimeStamp` without a timezone took part in ordering.** It is
  ill-formed, and now orders with nothing, like any other ill-formed literal.

### Changed

- **Whitespace around a value makes it ill-formed.** `" 42"^^xsd:integer`
  no longer satisfies `sh:datatype xsd:integer`, and no longer takes part in
  `sh:minInclusive` and the other ordering constraints. RDF compares the
  lexical form as written with the datatype's lexical space, and does not
  apply XML Schema's whitespace collapsing first.
- Data that relied on the loose checks above now gets
  `sh:DatatypeConstraintComponent` results. An ill-formed numeric literal is
  also incomparable, so a range constraint on it reports a violation.

### Known limits

- An `xsd:date` or `xsd:dateTime` whose year has more than nine digits is
  well-formed but not ordered: a range constraint on it reports a violation.
- `xsd:decimal` values, and an integer compared with a decimal or a float,
  are still ordered as 64-bit floats, so values that differ past about 16
  significant digits compare as equal.

## 0.8.2

### Fixed

- **Equal RDF 1.2 triple terms are one value** ([#19](https://github.com/Trivyn/snarl/issues/19)).
  Triple terms were compared and hashed by allocation, so two equal triple
  terms written separately were different values. Effects, now fixed:
  - a triple with a triple-term object stated twice counted as two triples,
    and as two values for `sh:maxCount` and qualified counts;
  - `sh:hasValue` with a triple term never matched the data;
  - `sh:intersection` over equal triple terms was empty;
  - `sh:targetNode` repeated with one triple term gave two focus nodes;
  - a rule whose conclusion has a triple-term object reported it as new on
    every run, so running a level to its fixpoint never settled.

  The data graph now numbers a triple term by the ids of its subject,
  predicate and object, so equal triple terms share one id and one copy. A
  shapes graph that holds triple terms is parsed from a copy with the same
  property. Constants in node expressions and `sh:targetNode` values are
  swapped for the data graph's copy.

### Breaking

- **C.** `SnarlDataGraph` gains a `triple_ids` map after `terms`. The struct
  is passed by value, so C callers must rebuild against the new header. The
  Rust crate's `SnarlDataGraphFfi` mirror is updated; the safe Rust API is
  unchanged.

## 0.8.1

For shapes graphs that keep `sh:SPARQLRule`s beside `sh:TripleRule`s, with a
caller that runs the SPARQL rules on its own engine. SHACL Core behavior is
unchanged, and so is 0.8.0 behavior with the default config, apart from the
first item.

### Changed

- **Validation that runs no rules ignores them.** Without `run_rules` and
  without `sh:entailment sh:Rules`, an `sh:SPARQLRule`, any other non-triple
  rule type, an ill-formed `sh:TripleRule` or a function expression inside a
  rule is no longer an error: the rules are not examined. In `--shacl12` mode
  the same holds for the rule-only 1.2 constructs (`sh:layer`, `sh:runOnce`,
  `sh:hasRule`, `sh:includesRuleSet`, `sh:ruleProcessor`,
  `sh:expectedPredicate`, `sh:tempTriple`, `sh:RuleSet`,
  `sh:SPARQLRuleTemplate`, global rules). Everything validation depends on
  still fails: function expressions in `sh:expression`, ill-formed node
  expressions used by constraints, unknown entailment regimes, and cyclic or
  over-deep node expressions anywhere, including inside rules. When rules run,
  an unexecutable rule fails as before.

### Added

- **`defer_sparql_rules`** (`ValidatorConfig`). When rules run, an
  `sh:SPARQLRule` is skipped and reported with its shape and order key. Only
  `rdf:type sh:SPARQLRule` is deferred; other unknown rule types still fail.
- **`order_min` / `order_max`** (`ValidatorConfig`). Run only the rules whose
  order key lies in the inclusive range. A key is the pair (shape `sh:order`,
  rule `sh:order`); in `--shacl12` mode the shape part is always 0.
- **Per-triple attribution.** Every inferred triple carries the rule node and
  focus node that produced it. A triple produced more than once in a pass is
  attributed to the first producer.

### Breaking

0.8.1 changes the inference API, although Cargo treats it as compatible with
0.8.0. Callers of `infer` or `validate_data_graph_with_inference` need to
update.

- **Rust.** `InferResult::Success` holds an `Inference` (was
  `Vec<Triple>`), and `validate_data_graph_with_inference` returns
  `(ValidatorResult, Inference)`. `Inference::triples()` gives the plain
  triples back. New types: `Inference`, `InferredTriple`, `DeferredRule`,
  `RuleOrder`.
- **C.** `ValidatorConfig` gains `defer_sparql_rules`, `order_min` and
  `order_max`. `InferOutput.inferred` and `ValidationOutcome.inferred` are
  lists of `InferredTriple` (was `Triple`), and both structs gain `deferred`.
  Initialize configs with `snarl_default_config()`.
- **Internal C symbols.** `snarl_shapes_graph_unsupported_feature_message`
  takes two more arguments.

### Unchanged

- The CLI has no new flags. It gains only the first item: validating without
  `--rules` no longer fails on a shapes graph that holds SPARQL rules.
- Generated with SLOP 0.5.3 against slop-rdf v0.6.2, as 0.8.0 was.
