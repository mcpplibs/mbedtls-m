// mcpplibs.mwrap.mbedtls.sha512 --- SHA-384 and SHA-512 of <mbedtls/sha512.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Written by tools/generate.py from the header; do not edit by hand.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/sha512.h>

export module mcpplibs.mwrap.mbedtls.sha512;

export {
using ::mbedtls_sha512_context;
using ::mbedtls_sha384_self_test;
using ::mbedtls_sha512;
using ::mbedtls_sha512_clone;
using ::mbedtls_sha512_finish;
using ::mbedtls_sha512_free;
using ::mbedtls_sha512_init;
using ::mbedtls_sha512_self_test;
using ::mbedtls_sha512_starts;
using ::mbedtls_sha512_update;
}
