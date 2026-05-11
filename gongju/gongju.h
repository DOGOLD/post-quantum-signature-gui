#ifndef GONGJU_H
#define GONGJU_H

#include <QString>
#include <QByteArray>

// 1. 生成密钥对
bool generate_keys(const QString& alg_name, const QString& pub_path, const QString& pri_path);

// 2. 文件签名 
bool sign_file(const QString& alg_name, const QString& file_path, const QString& pri_key_path, const QString& sig_path);

// 3. 验证签名 
bool verify_file(const QString& alg_name, const QString& file_path, const QString& pub_key_path, const QString& sig_path);

#endif 