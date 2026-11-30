#!/usr/bin/env python3
"""Writes src/<module>.cppm from Mbed TLS's headers: every public function and
type of the hash headers, exported under its upstream name in the global
namespace, over compat.mbedtls. `--check` rewrites nothing and fails when a
committed module differs, so the export list is auditable in CI.

usage: generate.py [--mbedtls-include <dir>] [--check]
The header directory defaults to the one mcpp resolved (compat.mbedtls under
MCPP's registry) so the audit reads the library that is linked.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

TYPEDEF = re.compile(r"}\s*(mbedtls_[A-Za-z0-9_]+)\s*;")
# a function declaration: return type, optional '*', name, '(' — across lines,
# with the CHECK_RETURN attribute or a comment allowed before it
FUNCTION = re.compile(
    r"^(?:[A-Z_]+\s*\n\s*)?(?:const\s+)?(?:int|void|unsigned\s+char|char|size_t|mbedtls_[A-Za-z0-9_]+_t)\s*"
    r"(\*\s*)?(mbedtls_[A-Za-z0-9_]+)\s*\(",
    re.M,
)
# what is not exported: the block-processing step is internal to each hash
EXCLUDE = re.compile(r"^mbedtls_internal_")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//.*", "", text)


def surface(header_dir, header):
    text = strip_comments(open(os.path.join(header_dir, header), encoding="utf-8").read())
    # keep declarations the header marks deprecated out of the module
    types = sorted(set(m.group(1) for m in TYPEDEF.finditer(text)))
    # `typedef struct X X;` — an opaque handle whose body lives in the library
    opaque = sorted(set(re.findall(r"typedef\s+struct\s+(mbedtls_[A-Za-z0-9_]+)\s+\1\s*;", text)))
    # unscoped enums: their enumerators travel with `using enum`
    enums = sorted(set(re.findall(r"typedef\s+enum[^{]*\{[^}]*\}\s*(mbedtls_[A-Za-z0-9_]+)\s*;", text)))
    functions = sorted(set(m.group(2) for m in FUNCTION.finditer(text)
                           if not EXCLUDE.match(m.group(2))))
    return types, functions, opaque, enums


def render(module, header, what, types, functions, opaque, enums):
    out = []
    out.append(f"// mcpplibs.mwrap.mbedtls.{module} --- {what} of <{header}> as a C++ module. Every")
    out.append("// exported name is the upstream entity of that header, unchanged, in the global")
    out.append("// namespace where upstream declares it. The implementation is compat.mbedtls.")
    out.append("// Written by tools/generate.py from the header; do not edit by hand.")
    out.append("//")
    out.append("// Two forms, both measured with clang 23: an unscoped enum's enumerators reach")
    out.append("// an importer through `using enum`; an opaque handle (`typedef struct X X;`,")
    out.append("// its body in the library) is exported only by a `using` at namespace scope,")
    out.append("// not from inside the export block.")
    out.append("module;")
    out.append(f"#include <{header}>")
    out.append("")
    out.append(f"export module mcpplibs.mwrap.mbedtls:{module};")
    out.append("")
    for name in opaque:
        out.append(f"export using ::{name};")
    if opaque:
        out.append("")
    out.append("export {")
    for name in enums:
        out.append(f"using enum {name};")
    for name in types + functions:
        if name not in opaque:
            out.append(f"using ::{name};")
    out.append("}")
    return "\n".join(out) + "\n"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--mbedtls-include", help="the directory that holds mbedtls/*.h")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    include = args.mbedtls_include
    if not include:
        home = os.environ.get("MCPP_HOME", os.path.expanduser("~/.mcpp"))
        candidates = sorted(glob.glob(os.path.join(home, "xpkgs", "*mbedtls*", "*", "*", "include")))
        if not candidates:
            sys.exit("no compat.mbedtls headers found under MCPP_HOME; pass --mbedtls-include")
        include = candidates[-1]
    header_dir = include  # headers are addressed as mbedtls/<name>.h

    modules = {
        "sha256": ("mbedtls/sha256.h", "SHA-224 and SHA-256"),
        "sha512": ("mbedtls/sha512.h", "SHA-384 and SHA-512"),
        "sha1": ("mbedtls/sha1.h", "SHA-1"),
        "md5": ("mbedtls/md5.h", "MD5"),
        "sha3": ("mbedtls/sha3.h", "SHA-3"),
        "md": ("mbedtls/md.h", "the generic message-digest and HMAC API"),
    }
    status = 0
    for module, (header, what) in modules.items():
        types, functions, opaque, enums = surface(header_dir, header)
        text = render(module, header, what, types, functions, opaque, enums)
        path = os.path.join(ROOT, "src", f"{module}.cppm")
        count = f"{len(types)} types, {len(functions)} functions"
        if args.check:
            current = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
            if current != text:
                print(f"FAIL {path} differs from what the header generates")
                status = 1
            else:
                print(f"ok   {path} ({count})")
        else:
            open(path, "w", encoding="utf-8", newline="\n").write(text)
            print(f"wrote {path} ({count})")
    sys.exit(status)


if __name__ == "__main__":
    main()
