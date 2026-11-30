// Each sub-module stands on its own, as the README and the mwrap spec name
// them: an importer that takes only `mcpplibs.mwrap.mbedtls.sha256` gets the
// SHA-256 API without the root. (mwrap-3.6.8.1: until then they were partitions
// of the root, and this import did not compile.)
import std;
import mcpplibs.mwrap.mbedtls.sha256;

namespace {

int failures = 0;
void check(bool ok, std::string_view what)
{
    if (!ok) ++failures;
    std::println("{} {}", ok ? "ok  " : "FAIL", what);
}

std::string hex(const unsigned char* bytes, std::size_t n)
{
    std::string out;
    for (std::size_t i = 0; i < n; ++i) out += std::format("{:02x}", bytes[i]);
    return out;
}

} // namespace

int main()
{
    // FIPS 180-2's vector for "abc", by the one-shot call.
    unsigned char out[32] = {};
    const int rc = mbedtls_sha256(reinterpret_cast<const unsigned char*>("abc"), 3, out, 0);
    check(rc == 0 && hex(out, 32) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
          "the sha256 sub-module alone hashes \"abc\" to the published digest");

    // The context type and the streaming calls come with it.
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);
    int rc2 = mbedtls_sha256_starts(&ctx, 0);
    rc2 |= mbedtls_sha256_update(&ctx, reinterpret_cast<const unsigned char*>("ab"), 2);
    rc2 |= mbedtls_sha256_update(&ctx, reinterpret_cast<const unsigned char*>("c"), 1);
    rc2 |= mbedtls_sha256_finish(&ctx, out);
    mbedtls_sha256_free(&ctx);
    check(rc2 == 0 && hex(out, 32) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
          "the sha256 sub-module alone streams the same bytes to the same digest");

    return failures == 0 ? 0 : 1;
}
