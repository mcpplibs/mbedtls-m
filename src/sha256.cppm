// mcpplibs.mwrap.mbedtls.sha256 --- SHA-224 and SHA-256 of <mbedtls/sha256.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Written by tools/generate.py from the header; do not edit by hand.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/sha256.h>

export module mcpplibs.mwrap.mbedtls:sha256;

export {
using ::mbedtls_sha256_context;
using ::mbedtls_sha224_self_test;
using ::mbedtls_sha256;
using ::mbedtls_sha256_clone;
using ::mbedtls_sha256_finish;
using ::mbedtls_sha256_free;
using ::mbedtls_sha256_init;
using ::mbedtls_sha256_self_test;
using ::mbedtls_sha256_starts;
using ::mbedtls_sha256_update;
}
