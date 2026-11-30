// A translation unit that both includes the upstream headers and imports the
// wrapper: every include comes before the first import (GCC rejects a header
// after an import of a module that already declared its entities), and the
// module's entities are the header's — checked where the language can check
// it, at compile time, through the types of the function pointers.
#include <mbedtls/md.h>
#include <mbedtls/md5.h>
#include <mbedtls/sha1.h>
#include <mbedtls/sha256.h>
#include <mbedtls/sha3.h>
#include <mbedtls/sha512.h>

import std;
import mcpplibs.mwrap.mbedtls;

namespace {

// the module's names have the header's types
static_assert(std::is_same_v<decltype(&mbedtls_sha256),
                             int (*)(const unsigned char*, std::size_t, unsigned char*, int)>);
static_assert(std::is_same_v<decltype(&mbedtls_md_hmac), int (*)(const mbedtls_md_info_t*, const unsigned char*,
                                                                 std::size_t, const unsigned char*, std::size_t,
                                                                 unsigned char*)>);
static_assert(std::is_same_v<mbedtls_sha256_context, ::mbedtls_sha256_context>);
static_assert(std::is_same_v<mbedtls_md_type_t, ::mbedtls_md_type_t>);
static_assert(MBEDTLS_MD_SHA256 == ::MBEDTLS_MD_SHA256);
static_assert(MBEDTLS_SHA3_256 == ::MBEDTLS_SHA3_256);

} // namespace

int main()
{
    unsigned char out[32] = {};
    // the same function through the header's name and the module's
    const int a = ::mbedtls_sha256(nullptr, 0, out, 0);
    const int b = mbedtls_sha256(nullptr, 0, out, 0);
    const bool same = a == 0 && b == 0 && &::mbedtls_sha256 == &mbedtls_sha256;
    std::println("{} header and module name the same mbedtls_sha256", same ? "ok  " : "FAIL");
    return same ? 0 : 1;
}
