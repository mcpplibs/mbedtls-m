// mcpplibs.mwrap.mbedtls.md5 --- MD5 of <mbedtls/md5.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Written by tools/generate.py from the header; do not edit by hand.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/md5.h>

export module mcpplibs.mwrap.mbedtls.md5;

export {
using ::mbedtls_md5_context;
using ::mbedtls_md5;
using ::mbedtls_md5_clone;
using ::mbedtls_md5_finish;
using ::mbedtls_md5_free;
using ::mbedtls_md5_init;
using ::mbedtls_md5_self_test;
using ::mbedtls_md5_starts;
using ::mbedtls_md5_update;
}
