> **本仓库已迁移。**它现在在 [mcpplibs/mwrap](https://github.com/mcpplibs/mwrap/tree/main/modules/mbedtls) 中作为 `mbedtls` feature 统一维护（`import mcpplibs.mwrap.mbedtls;`）。本仓库和已发布的包保持原样，不再发布新版本。

# mbedtls

> 以 C++23 模块使用 Mbed TLS 哈希：SHA-1、SHA-2、SHA-3、MD5、HMAC——import，而非 include。

[English](README.md) · **简体中文** · [上游](https://github.com/Mbed-TLS/mbedtls) · [发布](https://github.com/mcpplibs/mbedtls-m/releases) · [mcpp](https://github.com/mcpp-community/mcpp) · [索引](https://github.com/mcpplibs/mcpp-index)

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/mbedtls-m/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/mbedtls-m/actions/workflows/ci.yml)

上游 API 原样保留。`mbedtls_sha256`、`mbedtls_sha256_context`、`mbedtls_md_hmac`、
`mbedtls_md_info_from_type` 等都是 `<mbedtls/sha256.h>`、`<mbedtls/md.h>` 里的名字，位于上游声明它们
的全局命名空间。库本体是 `compat.mbedtls` 3.6.8，只编译一次；模块仅声明其接口。

## 模块

- `import mcpplibs.mwrap.mbedtls;`：以下全部模块
- `import mcpplibs.mwrap.mbedtls.sha256;`：`mbedtls_sha256_context`、`mbedtls_sha256_init` / `_free` /
  `_clone` / `_starts` / `_update` / `_finish`、`mbedtls_sha256`（`is224 = 1` 即 SHA-224）
- `import mcpplibs.mwrap.mbedtls.sha512;`：SHA-512 / SHA-384（`is384 = 1`）的同名接口
- `import mcpplibs.mwrap.mbedtls.sha1;`、`.md5`：SHA-1 与 MD5
- `import mcpplibs.mwrap.mbedtls.sha3;`：`mbedtls_sha3_id`（`MBEDTLS_SHA3_224` … `MBEDTLS_SHA3_512`）、
  `mbedtls_sha3_context`、`mbedtls_sha3`
- `import mcpplibs.mwrap.mbedtls.md;`：通用接口——`mbedtls_md_type_t`（`MBEDTLS_MD_SHA256` 等）、
  `mbedtls_md_info_from_type` / `_string` / `_ctx`、`mbedtls_md_get_name` / `_size` / `_type`、
  `mbedtls_md_context_t`、`mbedtls_md`、`mbedtls_md_hmac` 以及流式的 `mbedtls_md_hmac_*`

> 更多模块 API -> [Usage and API](docs/usage.md)

## 快速开始

```sh
mcpp new hash --template mcpplibs.mwrap.mbedtls@3.6.8.1
cd hash
mcpp run
```

默认模板打印一段文本或一个文件的 SHA-256、SHA-512 与 HMAC-SHA-256，并校验流式结果与一次调用一致。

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

## 导出了什么，依据是什么

`tools/generate.py` 读取 mcpp 解析到的 `compat.mbedtls` 包的六个头文件，据此生成 `src/<module>.cppm`：
每个公开函数与类型，沿用上游名字，别无其他。`tools/generate.py --check` 不改写任何文件，只在已提交的
模块与生成结果不一致时失败，因此导出表在 CI 中依照实际链接的库接受审计。

头文件的三个事实记录在生成文件里，均以 clang 23 实测：非作用域枚举的枚举量经 `using enum` 才能到达
导入方；不透明句柄（`typedef struct mbedtls_md_info_t mbedtls_md_info_t;`，其定义在库内）只能由命名空间
作用域上的 `using` 导出，放在 `export { … }` 块内无效；`mbedtls_internal_*_process` 是上游内部步骤，不导出。

`*_self_test` 函数由头文件声明，随其余接口一并导出；库只有在以 `MBEDTLS_SELF_TEST_C` 构建时才提供
它们的定义，`tests/linked.cpp` 会说明当前属于哪种情况。

同时包含头文件又导入本模块的翻译单元，须把所有 `#include` 放在第一个 `import` 之前。
`tests/header_mix_test.cpp` 通过函数指针的类型校验模块里的名字就是头文件里的名字。

## 构建与测试

Linux、macOS、Windows 的 CI 以 GCC 与 LLVM 构建模块并运行测试：每种哈希对空输入与 `abc` 的公开摘要值、
流式与一次调用一致、克隆、按类型与按名字的通用接口、RFC 4231 的 HMAC-SHA-256（一次调用与流式）、
头文件混用校验，以及每个导出函数可链接。CI 还运行导出审计（`tools/generate.py --check`），并从真实
安装运行默认模板。

## 许可证

包装层为 [Apache-2.0](LICENSE)，mcpp-community（[NOTICE](NOTICE)）。Mbed TLS 保持其
Apache-2.0 OR GPL-2.0-or-later 双许可（[upstream/mbedtls/LICENSE](upstream/mbedtls/LICENSE)、
[README](upstream/mbedtls/README.md)）。
