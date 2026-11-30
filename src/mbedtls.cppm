// mcpplibs.mwrap.mbedtls --- the root: every public sub-module below, re-exported.
// An importer takes the root for all of them, or one sub-module on its own
// (`mcpplibs.mwrap.mbedtls.sha256`, ...), as the mwrap spec names them.
// The names are Mbed TLS's own (mbedtls_sha256, mbedtls_md_hmac, ...), in the
// global namespace where upstream declares them. The implementation is
// compat.mbedtls. Written by hand: a root has nothing to read from a header.
export module mcpplibs.mwrap.mbedtls;

export import mcpplibs.mwrap.mbedtls.sha256;
export import mcpplibs.mwrap.mbedtls.sha512;
export import mcpplibs.mwrap.mbedtls.sha1;
export import mcpplibs.mwrap.mbedtls.md5;
export import mcpplibs.mwrap.mbedtls.sha3;
export import mcpplibs.mwrap.mbedtls.md;
