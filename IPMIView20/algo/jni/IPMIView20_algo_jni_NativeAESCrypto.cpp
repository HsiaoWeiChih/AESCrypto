#include <jni.h>
#include <string>
#include <cstring>
#include "IPMIView20_algo_jni_NativeAESCrypto.h"
#include "advobfuscator/aes_string.h"
#include "advobfuscator/bytes.h"
#include "AES/AES.h"


using namespace andrivet::advobfuscator;

static constexpr auto obf_key = "53 55 50 45 52 4D 49 43 52 4F 01 02 03 04 05 06"_obf_bytes; // compile-time AES obf
// static constexpr auto obf_key = "01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10"_obf_bytes;
static constexpr auto obf_iv = "01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10"_obf_bytes;

JNIEXPORT jbyteArray JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_getKey(JNIEnv* env, jobject thisObject) {
    auto key_bytes = obf_key.decode();  // std::array<uint8_t, N>
    jsize len = static_cast<jsize>(key_bytes.size());

    jbyteArray result = env->NewByteArray(len);
    env->SetByteArrayRegion(result, 0, len, reinterpret_cast<const jbyte*>(key_bytes.data()));
    return result;
}

JNIEXPORT jbyteArray JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_getIv(JNIEnv* env, jobject thisObject) {
    auto iv_arr = obf_iv.decode(); // std::array<std::uint8_t, 16>
    jsize len = static_cast<jsize>(iv_arr.size());

    jbyteArray result = env->NewByteArray(len);
    env->SetByteArrayRegion(result, 0, len, reinterpret_cast<const jbyte*>(iv_arr.data()));
    return result;
}

JNIEXPORT jstring JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_encrypt
(JNIEnv *env, jobject thisObject, jstring plain)
{
    const char* plainChars = env->GetStringUTFChars(plain, nullptr);
    std::string plain_str(plainChars);

    AES aes;

    auto decoded_key = obf_key.decode();
    auto decoded_iv = obf_iv.decode();
    std::deque<unsigned char> key_local(decoded_key.begin(), decoded_key.end());
    std::deque<unsigned char> iv_local(decoded_iv.begin(), decoded_iv.end());

    std::deque<Byte> plain_, out_;
    aes.convertSTRtoVEC(plain_str, plain_);

    bool res = aes.EncryptCBC(plain_, key_local, iv_local, out_);
    std::cout << (res ? "EncryptCBC Success" : "EncryptCBC Fail") << std::endl;

    // convert output to HEX string
    std::string hex_result;
    char buf[3];
    for (auto b : out_) {
        snprintf(buf, sizeof(buf), "%02X", b);
        hex_result += buf;
    }

    env->ReleaseStringUTFChars(plain, plainChars);
    return env->NewStringUTF(hex_result.c_str());
}

JNIEXPORT jstring JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_decrypt
(JNIEnv *env, jobject thisObject, jstring cipher)
{
    const char* cipher_hex = env->GetStringUTFChars(cipher, nullptr);

    // convert hex string to byte deque
    std::deque<unsigned char> cipher_bytes;
    for (size_t i = 0; i < strlen(cipher_hex); i += 2) {
        std::string byteStr(cipher_hex + i, 2);
        unsigned char byte = static_cast<unsigned char>(std::stoul(byteStr, nullptr, 16));
        cipher_bytes.push_back(byte);
    }

    AES aes;
    auto decoded_key = obf_key.decode();
    auto decoded_iv = obf_iv.decode();

    std::deque<unsigned char> key_local(decoded_key.begin(), decoded_key.end());
    std::deque<unsigned char> iv_local(decoded_iv.begin(), decoded_iv.end());
    std::deque<unsigned char> decrypted;

    bool res = aes.DecryptCBC(cipher_bytes, key_local, iv_local, decrypted);
    env->ReleaseStringUTFChars(cipher, cipher_hex);

    if (!res) {
        std::cout << "DecryptCBC Fail" << std::endl;
        return env->NewStringUTF("Decrypt failed");
    }

    std::cout << "DecryptCBC Success" << std::endl;

    // remove zero padding
    while (!decrypted.empty() && decrypted.back() == 0)
        decrypted.pop_back();

    // std::cout << "Decrypted raw bytes (" << decrypted.size() << "): ";
    // for (auto b : decrypted) printf("%02X ", b);
    // std::cout << std::endl;

    std::string plain_str(decrypted.begin(), decrypted.end());
    // std::cout << "As string: [" << plain_str << "]" << std::endl;

    return env->NewStringUTF(plain_str.c_str());
}
