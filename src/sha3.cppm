// mcpplibs.mwrap.mbedtls.sha3 --- SHA-3 of <mbedtls/sha3.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Written by tools/generate.py from the header; do not edit by hand.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/sha3.h>

export module mcpplibs.mwrap.mbedtls:sha3;

export {
using enum mbedtls_sha3_id;
using ::mbedtls_sha3_context;
using ::mbedtls_sha3_id;
using ::mbedtls_sha3;
using ::mbedtls_sha3_clone;
using ::mbedtls_sha3_finish;
using ::mbedtls_sha3_free;
using ::mbedtls_sha3_init;
using ::mbedtls_sha3_self_test;
using ::mbedtls_sha3_starts;
using ::mbedtls_sha3_update;
}
