// mcpplibs.mwrap.mbedtls.md --- the generic message-digest and HMAC API of <mbedtls/md.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Written by tools/generate.py from the header; do not edit by hand.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/md.h>

export module mcpplibs.mwrap.mbedtls:md;

export using ::mbedtls_md_info_t;

export {
using enum mbedtls_md_engine_t;
using enum mbedtls_md_type_t;
using ::mbedtls_md_context_t;
using ::mbedtls_md_engine_t;
using ::mbedtls_md_type_t;
using ::mbedtls_md;
using ::mbedtls_md_clone;
using ::mbedtls_md_file;
using ::mbedtls_md_finish;
using ::mbedtls_md_free;
using ::mbedtls_md_get_name;
using ::mbedtls_md_get_size;
using ::mbedtls_md_get_type;
using ::mbedtls_md_hmac;
using ::mbedtls_md_hmac_finish;
using ::mbedtls_md_hmac_reset;
using ::mbedtls_md_hmac_starts;
using ::mbedtls_md_hmac_update;
using ::mbedtls_md_info_from_ctx;
using ::mbedtls_md_info_from_string;
using ::mbedtls_md_info_from_type;
using ::mbedtls_md_init;
using ::mbedtls_md_list;
using ::mbedtls_md_setup;
using ::mbedtls_md_starts;
using ::mbedtls_md_update;
}
