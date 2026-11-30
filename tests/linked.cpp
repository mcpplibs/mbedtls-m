// Every exported function is provided by compat.mbedtls: taking its address
// links it. The self-test functions are linked only where the library was
// built with MBEDTLS_SELF_TEST_C, and say so otherwise.
import std;
import mcpplibs.mwrap.mbedtls;

namespace {
void* volatile sink;
template <class... F>
void link(F*... f)
{
    ((sink = reinterpret_cast<void*>(f)), ...);
}
} // namespace

int main()
{
    link(&mbedtls_sha256_init, &mbedtls_sha256_free, &mbedtls_sha256_clone, &mbedtls_sha256_starts,
         &mbedtls_sha256_update, &mbedtls_sha256_finish, &mbedtls_sha256,
         &mbedtls_sha512_init, &mbedtls_sha512_free, &mbedtls_sha512_clone, &mbedtls_sha512_starts,
         &mbedtls_sha512_update, &mbedtls_sha512_finish, &mbedtls_sha512,
         &mbedtls_sha1_init, &mbedtls_sha1_free, &mbedtls_sha1_clone, &mbedtls_sha1_starts,
         &mbedtls_sha1_update, &mbedtls_sha1_finish, &mbedtls_sha1,
         &mbedtls_md5_init, &mbedtls_md5_free, &mbedtls_md5_clone, &mbedtls_md5_starts, &mbedtls_md5_update,
         &mbedtls_md5_finish, &mbedtls_md5,
         &mbedtls_sha3_init, &mbedtls_sha3_free, &mbedtls_sha3_clone, &mbedtls_sha3_starts,
         &mbedtls_sha3_update, &mbedtls_sha3_finish, &mbedtls_sha3,
         &mbedtls_md_info_from_type, &mbedtls_md_info_from_string, &mbedtls_md_info_from_ctx, &mbedtls_md_list,
         &mbedtls_md_get_name, &mbedtls_md_get_size, &mbedtls_md_get_type,
         &mbedtls_md_init, &mbedtls_md_free, &mbedtls_md_setup, &mbedtls_md_clone, &mbedtls_md_starts,
         &mbedtls_md_update, &mbedtls_md_finish, &mbedtls_md, &mbedtls_md_file,
         &mbedtls_md_hmac_starts, &mbedtls_md_hmac_update, &mbedtls_md_hmac_finish, &mbedtls_md_hmac_reset,
         &mbedtls_md_hmac);
#if defined(MBEDTLS_SELF_TEST_C)
    link(&mbedtls_sha256_self_test, &mbedtls_sha224_self_test, &mbedtls_sha512_self_test,
         &mbedtls_sha384_self_test, &mbedtls_sha1_self_test, &mbedtls_md5_self_test, &mbedtls_sha3_self_test);
    std::println("ok   every exported function linked (self-tests included)");
#else
    std::println("ok   every exported function linked (the library was built without MBEDTLS_SELF_TEST_C: "
                 "the self-test functions are declared but not provided)");
#endif
    return 0;
}
