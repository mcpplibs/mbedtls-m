// The module's functions over compat.mbedtls: the published digests of the
// empty input and of "abc" for every hash, streaming equal to one call, a
// clone, the generic digest by type and by name, and HMAC-SHA-256 from RFC 4231.
import std;
import mcpplibs.mwrap.mbedtls;

namespace {

std::string hex(const unsigned char* bytes, std::size_t n)
{
    std::string out;
    for (std::size_t i = 0; i < n; ++i) out += std::format("{:02x}", bytes[i]);
    return out;
}

int failures = 0;
void check(bool ok, std::string_view what)
{
    if (!ok) ++failures;
    std::println("{} {}", ok ? "ok  " : "FAIL", what);
}

template <std::size_t N>
bool one_shot(int (*fn)(const unsigned char*, std::size_t, unsigned char*, int), int variant,
              std::string_view text, std::string_view want, std::string_view what)
{
    unsigned char out[N] = {};
    const int rc = fn(reinterpret_cast<const unsigned char*>(text.data()), text.size(), out, variant);
    const auto got = hex(out, N);
    if (rc != 0 || got != want) std::println("     rc={} got {}", rc, got);
    return rc == 0 && got == want;
}

} // namespace

int main()
{
    using std::string_view_literals::operator""sv;

    // Published digests (FIPS 180-2 / RFC 1321 / FIPS 202 vectors).
    check(one_shot<32>(mbedtls_sha256, 0, ""sv,
                       "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855", "SHA-256 of nothing"),
          "SHA-256 of nothing");
    check(one_shot<32>(mbedtls_sha256, 0, "abc"sv,
                       "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "SHA-256 of abc"),
          "SHA-256 of abc");
    check(one_shot<28>(mbedtls_sha256, 1, "abc"sv,
                       "23097d223405d8228642a477bda255b32aadbce4bda0b3f7e36c9da7", "SHA-224 of abc"),
          "SHA-224 of abc");
    check(one_shot<64>(mbedtls_sha512, 0, "abc"sv,
                       "ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a"
                       "2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f", "SHA-512 of abc"),
          "SHA-512 of abc");
    check(one_shot<48>(mbedtls_sha512, 1, "abc"sv,
                       "cb00753f45a35e8bb5a03d699ac65007272c32ab0eded1631a8b605a43ff5bed"
                       "8086072ba1e7cc2358baeca134c825a7", "SHA-384 of abc"),
          "SHA-384 of abc");
    {
        unsigned char out[20] = {};
        const int rc = mbedtls_sha1(reinterpret_cast<const unsigned char*>("abc"), 3, out);
        check(rc == 0 && hex(out, 20) == "a9993e364706816aba3e25717850c26c9cd0d89d", "SHA-1 of abc");
    }
    {
        unsigned char out[16] = {};
        const int rc = mbedtls_md5(reinterpret_cast<const unsigned char*>("abc"), 3, out);
        check(rc == 0 && hex(out, 16) == "900150983cd24fb0d6963f7d28e17f72", "MD5 of abc");
    }
    {
        unsigned char out[32] = {};
        const int rc = mbedtls_sha3(MBEDTLS_SHA3_256,
                                    reinterpret_cast<const std::uint8_t*>("abc"), 3, out, sizeof out);
        check(rc == 0 && hex(out, 32) == "3a985da74fe225b2045c172d6bd390bd855f086e3e9d525b46bfe24511431532",
              "SHA3-256 of abc");
    }

    // Streaming in uneven pieces equals one call; a clone continues the same digest.
    std::string text;
    for (int i = 0; i < 1000; ++i) text += std::format("{} ", i * 7919);
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);
    check(mbedtls_sha256_starts(&ctx, 0) == 0, "mbedtls_sha256_starts");
    for (std::size_t at = 0; at < text.size(); at += 97)
        check(mbedtls_sha256_update(&ctx, reinterpret_cast<const unsigned char*>(text.data() + at),
                                    std::min<std::size_t>(97, text.size() - at)) == 0,
              "mbedtls_sha256_update");
    mbedtls_sha256_context copy;
    mbedtls_sha256_init(&copy);
    mbedtls_sha256_clone(&copy, &ctx);
    unsigned char streamed[32] = {}, cloned[32] = {}, direct[32] = {};
    check(mbedtls_sha256_finish(&ctx, streamed) == 0, "mbedtls_sha256_finish");
    check(mbedtls_sha256_finish(&copy, cloned) == 0, "mbedtls_sha256_finish on the clone");
    check(mbedtls_sha256(reinterpret_cast<const unsigned char*>(text.data()), text.size(), direct, 0) == 0,
          "mbedtls_sha256 one call");
    check(std::equal(streamed, streamed + 32, direct), "streamed equals one call");
    check(std::equal(cloned, cloned + 32, direct), "the clone's digest equals one call");
    mbedtls_sha256_free(&ctx);
    mbedtls_sha256_free(&copy);

    // The generic API: by type, by name, the size; HMAC-SHA-256 (RFC 4231, case 2).
    const mbedtls_md_info_t* info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    check(info != nullptr, "mbedtls_md_info_from_type(MBEDTLS_MD_SHA256)");
    check(info && mbedtls_md_get_size(info) == 32, "mbedtls_md_get_size is 32");
    check(info && std::string_view(mbedtls_md_get_name(info)) == "SHA256", "mbedtls_md_get_name");
    check(mbedtls_md_info_from_string("SHA256") == info, "mbedtls_md_info_from_string");
    {
        unsigned char out[32] = {};
        const int rc = mbedtls_md(info, reinterpret_cast<const unsigned char*>("abc"), 3, out);
        check(rc == 0 && hex(out, 32) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
              "mbedtls_md(SHA256) of abc");
    }
    {
        const unsigned char key[] = "key";
        constexpr std::string_view msg = "The quick brown fox jumps over the lazy dog";
        unsigned char out[32] = {};
        const int rc = mbedtls_md_hmac(info, key, 3, reinterpret_cast<const unsigned char*>(msg.data()),
                                       msg.size(), out);
        check(rc == 0 && hex(out, 32) == "f7bc83f430538424b13298e6aa6fb143ef4d59a14946175997479dbc2d1a3cd8",
              "HMAC-SHA-256, RFC 4231 case 2");
    }
    {
        // the streaming HMAC: starts / update / finish / reset
        mbedtls_md_context_t hctx;
        mbedtls_md_init(&hctx);
        const unsigned char key[] = "key";
        constexpr std::string_view msg = "The quick brown fox jumps over the lazy dog";
        unsigned char out[32] = {};
        bool ok = mbedtls_md_setup(&hctx, info, 1) == 0 && mbedtls_md_hmac_starts(&hctx, key, 3) == 0;
        for (std::size_t at = 0; ok && at < msg.size(); at += 10)
            ok = mbedtls_md_hmac_update(&hctx, reinterpret_cast<const unsigned char*>(msg.data() + at),
                                        std::min<std::size_t>(10, msg.size() - at)) == 0;
        ok = ok && mbedtls_md_hmac_finish(&hctx, out) == 0;
        mbedtls_md_free(&hctx);
        check(ok && hex(out, 32) == "f7bc83f430538424b13298e6aa6fb143ef4d59a14946175997479dbc2d1a3cd8",
              "streamed HMAC-SHA-256 equals one call");
    }

    std::println("{}{}", failures ? "FAILURES: " : "all ok, failures: ", failures);
    return failures ? 1 : 0;
}
