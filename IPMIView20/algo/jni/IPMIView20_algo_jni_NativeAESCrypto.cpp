#include <jni.h>
#include <string>
#include "IPMIView20_algo_jni_NativeAESCrypto.h"
#include "advobfuscator/aes_string.h"
#include "advobfuscator/bytes.h"
#include "AES/AES.h"


using namespace andrivet::advobfuscator;

static constexpr auto obf_key = "SUPERMICRO123456"_aes; // compile-time AES obf
static constexpr auto obf_iv = "01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10"_obf_bytes;

JNIEXPORT jbyteArray JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_getKey(JNIEnv* env, jobject /*obj*/) {
    std::string key_str = obf_key.decrypt();   // AesString -> std::string
    jsize len = (jsize)key_str.size();
    jbyteArray result = env->NewByteArray(len);
    env->SetByteArrayRegion(result, 0, len, reinterpret_cast<const jbyte*>(key_str.data()));
    return result;
}

JNIEXPORT jbyteArray JNICALL Java_IPMIView20_algo_jni_NativeAESCrypto_getIv(JNIEnv* env, jobject /*obj*/) {
    auto iv_arr = obf_iv.decode(); // std::array<std::uint8_t, 16>
    jsize len = static_cast<jsize>(iv_arr.size());

    jbyteArray result = env->NewByteArray(len);
    env->SetByteArrayRegion(result, 0, len, reinterpret_cast<const jbyte*>(iv_arr.data()));
    return result;
}

JNIEXPORT jstring JNICALL Java_com_supermicro_ipmi_algo_jni_NativeAESCrypto_encrypt
(JNIEnv *env, jobject thisObject, jstring plain, jstring key, jstring iv)
{
    /*
    const char *nativePlainTextString = env->GetStringUTFChars(plaintextStr, 0);
    const char *nativeAnnotationString = env->GetStringUTFChars(annotationStr, 0);

    unsigned char *plaintext = reinterpret_cast<unsigned char *>(const_cast<char *>(nativePlainTextString));
    unsigned char *annotation = reinterpret_cast<unsigned char *>(const_cast<char *>(nativeAnnotationString));

    unsigned char *encryptedMessage = AESEncrypt(plaintext, annotation);

    jbyteArray jData = env->NewByteArray(16);
    env->ReleaseStringUTFChars(plaintextStr, nativePlainTextString);
    env->ReleaseStringUTFChars(annotationStr, nativeAnnotationString);
    env->SetByteArrayRegion(jData, 0, 16, reinterpret_cast<const jbyte *>(encryptedMessage));
    
    return jData;
    */
    const char* plainChars = env->GetStringUTFChars(plain, nullptr);
    const char* keyChars = env->GetStringUTFChars(key, nullptr);
    const char* ivChars = env->GetStringUTFChars(iv, nullptr);
    std::string plain_str(plainChars);
    std::string key_str(keyChars);
    std::string iv_str(ivChars);

    //std::cout<<"plain_str:[" << plain_str << "]" << std::endl;
    //std::cout<<"key_str:[" << key_str << "]" << std::endl;
    //std::cout<<"iv_str:[" << iv_str << "]" << std::endl;

    deque<Byte> key_, plain_, iv_, out_;
    bool res;

    AES aes;
    aes.convertSTRtoVEC(key_str, key_);
    aes.convertSTRtoVEC(plain_str, plain_);
    aes.convertSTRtoVEC(iv_str, iv_);

    //res = aes.EncryptCBC(plain_, key_, iv_, out_);

    // res = OBFUSCATED_CALL_RET(bool, EncryptCBC, plain_, key_, iv_, out_);

    string result = "";

    /*
    for (Byte b : out_) {
        //std::cout << std::hex << (b) << ' ';

        std::stringstream ss;
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(b);

        std::string hexStr = ss.str();
        //std::cout << hexStr << " ";
        result += hexStr;
    }
    */
    aes.convertVECtoSTR(out_, result);
    //std::cout << std::endl;

    std::cout << "internal : " << result << std::endl;

    //Byte* myArray = new Byte[out_.size()];

    // Copy elements
    //std::copy(out_.begin(), out_.end(), myArray);

    //return env->NewStringUTF((const char *)myArray);
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT jstring JNICALL Java_com_supermicro_ipmi_algo_jni_NativeAESCrypto_decrypt
(JNIEnv *env, jobject thisObject, jstring cipher, jstring key, jstring iv)
{
    /*
    jbyte *byteArrayElements = env->GetByteArrayElements(ciphertextStr, nullptr);

    const char *nativeAnnotationString = env->GetStringUTFChars(annotationStr, 0);

    unsigned char *cipherCharPointer = reinterpret_cast<unsigned char *>(byteArrayElements);

    unsigned char *annotation = reinterpret_cast<unsigned char *>(const_cast<char *>(nativeAnnotationString));

    unsigned char *decryptedMessage = AESDecrypt(cipherCharPointer, annotation);

    env->ReleaseByteArrayElements(ciphertextStr, byteArrayElements, 0);
    env->ReleaseStringUTFChars(annotationStr, nativeAnnotationString);
    
    return env->NewStringUTF((const char *)decryptedMessage);
    */
    
    const char* cipherChars = env->GetStringUTFChars(cipher, nullptr);
    const char* keyChars = env->GetStringUTFChars(key, nullptr);
    const char* ivChars = env->GetStringUTFChars(iv, nullptr);

    std::string cipher_str(cipherChars);
    std::string key_str(keyChars);
    std::string iv_str(ivChars);

    deque<Byte> key_, cipher_, iv_, plain_;
    bool res;

    AES aes;
    aes.convertSTRtoVEC(key_str, key_);
    aes.convertSTRtoVEC(cipher_str, cipher_);
    aes.convertSTRtoVEC(iv_str, iv_);

    res = aes.DecryptCBC(cipher_, key_, iv_, plain_);

    Byte* myArray = new Byte[plain_.size()];

    // Copy elements
    std::copy(plain_.begin(), plain_.end(), myArray);

    return env->NewStringUTF((const char *)myArray);
}