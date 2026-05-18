# Post-Quantum Signature Tool

基于 liboqs 和 Qt6 开发的后量子数字签名桌面工具，支持多种后量子签名算法。

## 功能特性

- 🔐 **密钥生成** - 支持生成多种后量子密码算法的密钥对
- ✍️ **文件签名** - 对任意文件进行后量子签名
- ✅ **签名验证** - 验证文件签名的正确性

## 支持的算法

| 算法 | 类型 | 说明 |
|------|------|------|
| ML-DSA-44/65/87 | 格基签名 | NIST 后量子标准 |
| Falcon-512/1024 | 格基签名 | 基于 NTRU，紧凑签名 |
| SLH_DSA-* | 基于哈希 | 无密钥暴露风险 |
| MAYO-1 | 多变量方程 | 油醋签名方案 |
| cross-rsdp-128-balanced | 格密码 | CROSS 算法族 |
| OV-Is | 其他 | 特殊签名方案 |
| SNOVA_24_5_4 | 多变量 | SNOVA 算法 |

## 技术栈

- **GUI 框架**: Qt 6.11.0
- **密码学库**: liboqs (Open Quantum Safe)
- **编程语言**: C++
- **开发环境**: Visual Studio 2022

## 项目结构

```
gongju/
├── main.cpp              # 程序入口
├── mainwindow.h/cpp      # 主窗口 UI
├── gongju.h/cpp          # 核心密码学函数
├── gongju.ui             # Qt Designer UI 文件
├── gongju.qrc            # Qt 资源文件
└── gongju.vcxproj        # VS 项目文件
```

## 编译说明

### 环境要求

1. **Visual Studio 2022** (v145 工具集)
2. **Qt 6.11.0** (MSVC2022 64-bit)
3. **liboqs** (已编译，路径: `D:\bishe2\liboqs`)

### 编译步骤

1. 使用 Visual Studio 打开 `gongju.slnx`
2. 配置 liboqs 库的包含目录和库目录：
   - 包含目录: `D:\bishe2\liboqs\dist\include`
   - 库目录: `D:\bishe2\liboqs\dist\lib`
   - 附加依赖项: `oqs.lib`
3. 选择 Release|x64 配置
4. 编译运行

## 使用说明

1. **生成密钥**: 选择算法 → 选择保存文件夹 → 点击"生成密钥对"
2. **文件签名**: 选择源文件 → 选择私钥 → 设置签名输出路径 → 点击"执行签名"
3. **验证签名**: 选择源文件 → 选择公钥 → 选择签名文件 → 点击"执行验证"

## 关于后量子密码

后量子密码学（Post-Quantum Cryptography）旨在研究能够抵御量子计算机攻击的密码算法。随着量子计算的发展，传统 RSA、ECC 等算法面临被量子计算机破解的风险。liboqs 提供了多种已被 NIST 标准化的后量子算法的实现。

## License

MIT License

## 项目声明

**项目名称**：基于NIST标准化的后量子签名算法的系统设计

**项目作者**：Chen LinBin

**作者单位**：暨南大学网络空间安全学院

**开发语言**：C++

**框架**：Qt 6.11.0

**核心技术**：后量子密码学、liboqs、ML-DSA、Falcon、SLH-DSA
