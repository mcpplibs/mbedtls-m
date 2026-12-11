> **This repository has moved.** It is maintained in [mcpplibs/mwrap](https://github.com/mcpplibs/mwrap/tree/main/modules/mbedtls) as the `mbedtls` feature (`import mcpplibs.mwrap.mbedtls;`). This repository and its published packages stay as they are and get no new releases.

# mbedtls

> Mbed TLS hashes through C++23 modules: SHA-1, SHA-2, SHA-3, MD5, HMAC — import, don't include.

**English** · [简体中文](README.zh.md) · [Upstream](https://github.com/Mbed-TLS/mbedtls) · [Releases](https://github.com/mcpplibs/mbedtls-m/releases) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/mbedtls-m/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/mbedtls-m/actions/workflows/ci.yml)

The upstream API is unchanged. `mbedtls_sha256`, `mbedtls_sha256_context`, `mbedtls_md_hmac`,
`mbedtls_md_info_from_type` and the rest are the names of `<mbedtls/sha256.h>` and `<mbedtls/md.h>`,
in the global namespace where upstream declares them. The library is `compat.mbedtls` 3.6.8,
built once; the modules only declare its interface.

## Modules

- `import mcpplibs.mwrap.mbedtls;`: every module below
- `import mcpplibs.mwrap.mbedtls.sha256;`: `mbedtls_sha256_context`, `mbedtls_sha256_init` / `_free` /
  `_clone` / `_starts` / `_update` / `_finish`, `mbedtls_sha256` (SHA-224 with `is224 = 1`)
- `import mcpplibs.mwrap.mbedtls.sha512;`: the same for SHA-512 / SHA-384 (`is384 = 1`)
- `import mcpplibs.mwrap.mbedtls.sha1;`, `.md5`: SHA-1 and MD5
- `import mcpplibs.mwrap.mbedtls.sha3;`: `mbedtls_sha3_id` (`MBEDTLS_SHA3_224` … `MBEDTLS_SHA3_512`),
  `mbedtls_sha3_context`, `mbedtls_sha3`
- `import mcpplibs.mwrap.mbedtls.md;`: the generic API — `mbedtls_md_type_t` (`MBEDTLS_MD_SHA256`, …),
  `mbedtls_md_info_from_type` / `_string` / `_ctx`, `mbedtls_md_get_name` / `_size` / `_type`,
  `mbedtls_md_context_t`, `mbedtls_md`, `mbedtls_md_hmac` and the streaming `mbedtls_md_hmac_*`

> More Modules API -> [Usage and API](docs/usage.md)

## Getting started

```sh
mcpp new hash --template mcpplibs.mwrap.mbedtls@3.6.8.1
cd hash
mcpp run
```

The default template prints the SHA-256, SHA-512 and HMAC-SHA-256 of a text or a file, and checks
that streaming gives the same SHA-256.

```toml
[dependencies]
mcpplibs.mwrap.mbedtls = "3.6.8.1"
```

```cpp
import std;
import mcpplibs.mwrap.mbedtls;

int main() {
    unsigned char out[32];
    mbedtls_sha256(reinterpret_cast<const unsigned char*>("abc"), 3, out, 0);
    for (auto b : out) std::print("{:02x}", b);   // ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
}
```

## What is exported, and how it is known

`tools/generate.py` reads the six headers of the `compat.mbedtls` package mcpp resolved and writes
`src/<module>.cppm` from them: every public function and type, under its upstream name, nothing
else. `tools/generate.py --check` rewrites nothing and fails when a committed module differs, so
the export list is audited in CI against the library that is linked.

Three facts of the headers are recorded in the generated files, each measured with clang 23:

- an unscoped enum's enumerators reach an importer through `using enum`, not through `using`;
- an opaque handle (`typedef struct mbedtls_md_info_t mbedtls_md_info_t;`, its body in the library)
  is exported only by a `using` at namespace scope, not from inside an `export { … }` block;
- the `mbedtls_internal_*_process` steps are upstream's own and are not exported.

The `*_self_test` functions are declared by the headers and exported with the rest; the library
links them only where it was built with `MBEDTLS_SELF_TEST_C`, and `tests/linked.cpp` says which.

A translation unit that both includes the headers and imports the wrapper puts every `#include`
before the first `import`. `tests/header_mix_test.cpp` checks that the module's names are the
header's, through the types of the function pointers.

## Build and testing

Linux, macOS and Windows CI build the modules with GCC and LLVM and run the tests: the published
digests of the empty input and of `abc` for every hash, streaming equal to one call, a clone,
the generic API by type and by name, HMAC-SHA-256 from RFC 4231 (one call and streamed), the
header-mixing check and every exported function linked. CI also runs the export audit
(`tools/generate.py --check`) and, from a real install, the default template.

## License

[Apache-2.0](LICENSE) for the wrapper, by mcpp-community ([NOTICE](NOTICE)). Mbed TLS remains
under its dual Apache-2.0 OR GPL-2.0-or-later license
([upstream/mbedtls/LICENSE](upstream/mbedtls/LICENSE), [README](upstream/mbedtls/README.md)).
