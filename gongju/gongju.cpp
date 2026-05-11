#include "gongju.h"
#include <oqs/oqs.h>
#include <QFile>
#include <QMessageBox>


static int get_alg_index(const QString& alg_name) {
 

    // 1. ML-DSA 系列
    if (alg_name == "ML-DSA-44") return 0; 
    if (alg_name == "ML-DSA-65") return 1; 
    if (alg_name == "ML-DSA-87") return 2; 

    // 2. Falcon 系列
    if (alg_name == "Falcon-512") return 3;
    if (alg_name == "Falcon-1024") return 4;

    // 3. SLH-DSA 系列 
   
    if (alg_name == "SLH_DSA_PURE_SHAKE_128S") return 5;
    if (alg_name == "SLH_DSA_PURE_SHAKE_128F") return 6;
    if (alg_name == "SLH_DSA_PURE_SHA3_256S") return 7;

    // 4. MAYO
    if (alg_name == "MAYO-1") return 8;

    // 5. 其他特殊算法 
    if (alg_name == "cross-rsdp-128-balanced") return 9;
    if (alg_name == "OV-Is") return 10;
    if (alg_name == "SNOVA_24_5_4") return 11;

    // 如果上面都不匹配，返回 -1
    return -1;
}

// 辅助：读取文件
static bool read_file(const QString& path, QByteArray& data) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    data = f.readAll();
    f.close();
    return true;
}

// 辅助：写入文件
static bool write_file(const QString& path, const QByteArray& data) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return false;
    f.write(data);
    f.close();
    return true;
}

// --- 1. 生成密钥对 ---
bool generate_keys(const QString& alg_name, const QString& pub_path, const QString& pri_path) {
    OQS_SIG* sig = nullptr;
    uint8_t* public_key = nullptr;
    uint8_t* secret_key = nullptr;
    bool ret = false;

    int index = get_alg_index(alg_name);
    if (index < 0) return false; // 算法未找到

    // 使用索引获取算法对象
    sig = OQS_SIG_new(OQS_SIG_alg_identifier(index));
    if (sig == NULL) return false;

    public_key = (uint8_t*)malloc(sig->length_public_key);
    secret_key = (uint8_t*)malloc(sig->length_secret_key);

    if (public_key == NULL || secret_key == NULL) goto err;

    if (OQS_SIG_keypair(sig, public_key, secret_key) != OQS_SUCCESS) goto err;

    if (!write_file(pub_path, QByteArray((char*)public_key, sig->length_public_key))) goto err;
    if (!write_file(pri_path, QByteArray((char*)secret_key, sig->length_secret_key))) goto err;

    ret = true;

err:
    if (sig) OQS_SIG_free(sig);
    if (public_key) free(public_key);
    if (secret_key) free(secret_key);
    return ret;
}

// --- 2. 文件签名 ---
bool sign_file(const QString& alg_name, const QString& file_path, const QString& pri_key_path, const QString& sig_path) {
    OQS_SIG* sig = nullptr;
    uint8_t* secret_key = nullptr;
    uint8_t* signature = nullptr;
    size_t signature_len;
    bool ret = false;
    QByteArray file_data, key_data;

    int index = get_alg_index(alg_name);
    if (index < 0) return false;

    sig = OQS_SIG_new(OQS_SIG_alg_identifier(index));
    if (sig == NULL) return false;

    if (!read_file(pri_key_path, key_data)) goto err;
    // 注意：不同算法的密钥长度不同，这里必须严格匹配
    if (key_data.size() != (int)sig->length_secret_key) goto err;

    secret_key = (uint8_t*)malloc(sig->length_secret_key);
    memcpy(secret_key, key_data.constData(), sig->length_secret_key);

    if (!read_file(file_path, file_data)) goto err;

    signature = (uint8_t*)malloc(sig->length_signature);
    if (signature == NULL) goto err;

    if (OQS_SIG_sign(sig, signature, &signature_len,
        (const uint8_t*)file_data.constData(), file_data.size(),
        secret_key) != OQS_SUCCESS) goto err;

    if (!write_file(sig_path, QByteArray((char*)signature, signature_len))) goto err;

    ret = true;

err:
    if (sig) OQS_SIG_free(sig);
    if (secret_key) free(secret_key);
    if (signature) free(signature);
    return ret;
}

// --- 3. 验证签名 ---
bool verify_file(const QString& alg_name, const QString& file_path, const QString& pub_key_path, const QString& sig_path) {
    OQS_SIG* sig = nullptr;
    uint8_t* public_key = nullptr;
    bool ret = false;
    QByteArray file_data, key_data, sig_data;

    int index = get_alg_index(alg_name);
    if (index < 0) return false;

    sig = OQS_SIG_new(OQS_SIG_alg_identifier(index));
    if (sig == NULL) return false;

    if (!read_file(pub_key_path, key_data)) goto err;
    if (key_data.size() != (int)sig->length_public_key) goto err;

    public_key = (uint8_t*)malloc(sig->length_public_key);
    memcpy(public_key, key_data.constData(), sig->length_public_key);

    if (!read_file(file_path, file_data)) goto err;
    if (!read_file(sig_path, sig_data)) goto err;

    
    if (sig_data.size() > (int)sig->length_signature) goto err;

    if (OQS_SIG_verify(sig,
        (const uint8_t*)file_data.constData(), file_data.size(),
        (const uint8_t*)sig_data.constData(), sig_data.size(),
        public_key) == OQS_SUCCESS) {
        ret = true;
    }

err:
    if (sig) OQS_SIG_free(sig);
    if (public_key) free(public_key);
    return ret;
}