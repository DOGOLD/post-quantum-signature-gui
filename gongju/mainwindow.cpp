#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("多算法后量子签名工具 (OQS)");
    resize(650, 500);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    tabWidget = new QTabWidget(this);
    mainLayout->addWidget(tabWidget);

    // --- 全局算法选择区域  ---
    QWidget* tab1 = new QWidget();
    tabWidget->addTab(tab1, "生成密钥");

    QVBoxLayout* layout1 = new QVBoxLayout(tab1);

    // 1. 算法选择
    QHBoxLayout* l_alg = new QHBoxLayout();
    l_alg->addWidget(new QLabel("当前算法:"));
    combo_alg_select = new QComboBox();
    // 添加你提供的所有算法
    combo_alg_select->addItems({
        "ML-DSA-44", "ML-DSA-65", "ML-DSA-87",
        "Falcon-512", "Falcon-1024",
        "SLH_DSA_PURE_SHAKE_128S", "SLH_DSA_PURE_SHAKE_128F", "SLH_DSA_PURE_SHA3_256S",
        "MAYO-1",
        "cross-rsdp-128-balanced",
        "OV-Is",
        "SNOVA_24_5_4"
        });
    combo_alg_select->setCurrentText("ML-DSA-44"); 
    l_alg->addWidget(combo_alg_select);

    // 2. 路径选择
    dirEdit1 = new QLineEdit();
    dirEdit1->setPlaceholderText("请选择文件夹...");
    dirEdit1->setReadOnly(true);
    QPushButton* btnSelDir = new QPushButton("选择文件夹");
    connect(btnSelDir, &QPushButton::clicked, this, [=]() {
        QString dir = QFileDialog::getExistingDirectory(this, "选择文件夹", QDir::homePath());
        if (!dir.isEmpty()) dirEdit1->setText(dir);
        });

  
    QPushButton* btnGen = new QPushButton("生成密钥对");
    btnGen->setStyleSheet("font-weight: bold; height: 30px;");
    connect(btnGen, &QPushButton::clicked, this, &MainWindow::on_generate_keys);

    layout1->addLayout(l_alg);
    layout1->addWidget(new QLabel("密钥保存位置:"));
    layout1->addWidget(dirEdit1);
    layout1->addWidget(btnSelDir);
    layout1->addSpacing(20);
    layout1->addWidget(btnGen);
    layout1->addStretch();


    // --- Tab 2: 签名 ---
    QWidget* tab2 = new QWidget();
    tabWidget->addTab(tab2, "文件签名");
    QVBoxLayout* layout2 = new QVBoxLayout(tab2);

    fileEdit2 = new QLineEdit(); fileEdit2->setReadOnly(true);
    QPushButton* btnFile2 = new QPushButton("浏览");
    connect(btnFile2, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getOpenFileName(this, "选择文件");
        if (!f.isEmpty()) fileEdit2->setText(f);
        });
    QHBoxLayout* l2_1 = new QHBoxLayout(); l2_1->addWidget(new QLabel("源文件:")); l2_1->addWidget(fileEdit2); l2_1->addWidget(btnFile2);

    keyEdit2 = new QLineEdit(); keyEdit2->setReadOnly(true);
    QPushButton* btnKey2 = new QPushButton("浏览");
    connect(btnKey2, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getOpenFileName(this, "选择私钥");
        if (!f.isEmpty()) keyEdit2->setText(f);
        });
    QHBoxLayout* l2_2 = new QHBoxLayout(); l2_2->addWidget(new QLabel("私钥:")); l2_2->addWidget(keyEdit2); l2_2->addWidget(btnKey2);

    outEdit2 = new QLineEdit();
    QPushButton* btnOut2 = new QPushButton("保存");
    connect(btnOut2, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getSaveFileName(this, "保存签名");
        if (!f.isEmpty()) outEdit2->setText(f);
        });
    QHBoxLayout* l2_3 = new QHBoxLayout(); l2_3->addWidget(new QLabel("输出:")); l2_3->addWidget(outEdit2); l2_3->addWidget(btnOut2);

    QPushButton* btnSign = new QPushButton("执行签名");
    btnSign->setStyleSheet("font-weight: bold; height: 30px;");
    connect(btnSign, &QPushButton::clicked, this, &MainWindow::on_sign_file);

    layout2->addLayout(l2_1);
    layout2->addLayout(l2_2);
    layout2->addLayout(l2_3);
    layout2->addSpacing(20);
    layout2->addWidget(btnSign);
    layout2->addStretch();


    // --- Tab 3: 验签 ---
    QWidget* tab3 = new QWidget();
    tabWidget->addTab(tab3, "验证签名");
    QVBoxLayout* layout3 = new QVBoxLayout(tab3);

    fileEdit3 = new QLineEdit(); fileEdit3->setReadOnly(true);
    QPushButton* btnFile3 = new QPushButton("浏览");
    connect(btnFile3, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getOpenFileName(this, "选择文件");
        if (!f.isEmpty()) fileEdit3->setText(f);
        });
    QHBoxLayout* l3_1 = new QHBoxLayout(); l3_1->addWidget(new QLabel("源文件:")); l3_1->addWidget(fileEdit3); l3_1->addWidget(btnFile3);

    keyEdit3 = new QLineEdit(); keyEdit3->setReadOnly(true);
    QPushButton* btnKey3 = new QPushButton("浏览");
    connect(btnKey3, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getOpenFileName(this, "选择公钥");
        if (!f.isEmpty()) keyEdit3->setText(f);
        });
    QHBoxLayout* l3_2 = new QHBoxLayout(); l3_2->addWidget(new QLabel("公钥:")); l3_2->addWidget(keyEdit3); l3_2->addWidget(btnKey3);

    sigEdit3 = new QLineEdit(); sigEdit3->setReadOnly(true);
    QPushButton* btnSig3 = new QPushButton("浏览");
    connect(btnSig3, &QPushButton::clicked, this, [=]() {
        QString f = QFileDialog::getOpenFileName(this, "选择签名");
        if (!f.isEmpty()) sigEdit3->setText(f);
        });
    QHBoxLayout* l3_3 = new QHBoxLayout(); l3_3->addWidget(new QLabel("签名:")); l3_3->addWidget(sigEdit3); l3_3->addWidget(btnSig3);

    QPushButton* btnVerify = new QPushButton("执行验证");
    btnVerify->setStyleSheet("font-weight: bold; height: 30px;");
    connect(btnVerify, &QPushButton::clicked, this, &MainWindow::on_verify_file);

    layout3->addLayout(l3_1);
    layout3->addLayout(l3_2);
    layout3->addLayout(l3_3);
    layout3->addSpacing(20);
    layout3->addWidget(btnVerify);
    layout3->addStretch();
}

MainWindow::~MainWindow() {}



void MainWindow::on_generate_keys()
{
    QString alg = combo_alg_select->currentText(); 
    QString dir = dirEdit1->text();
    if (dir.isEmpty()) { QMessageBox::warning(this, "错误", "请选择文件夹"); return; }

    QString pub = dir + "/public.key";
    QString pri = dir + "/private.key";

    if (generate_keys(alg, pub, pri)) {
        QMessageBox::information(this, "成功", QString("算法 [%1] 密钥生成成功！").arg(alg));
    }
    else {
        QMessageBox::critical(this, "失败", QString("算法 [%1] 生成失败！请检查索引映射。").arg(alg));
    }
}

void MainWindow::on_sign_file()
{
    QString alg = combo_alg_select->currentText(); 
    if (fileEdit2->text().isEmpty() || keyEdit2->text().isEmpty() || outEdit2->text().isEmpty()) {
        QMessageBox::warning(this, "错误", "请填写完整路径"); return;
    }

    if (sign_file(alg, fileEdit2->text(), keyEdit2->text(), outEdit2->text())) {
        QMessageBox::information(this, "成功", "签名成功！");
    }
    else {
        QMessageBox::critical(this, "失败", "签名失败！请确认算法选择是否与密钥匹配。");
    }
}

void MainWindow::on_verify_file()
{
    QString alg = combo_alg_select->currentText();
    if (fileEdit3->text().isEmpty() || keyEdit3->text().isEmpty() || sigEdit3->text().isEmpty()) {
        QMessageBox::warning(this, "错误", "请填写完整路径"); return;
    }

    if (verify_file(alg, fileEdit3->text(), keyEdit3->text(), sigEdit3->text())) {
        QMessageBox::information(this, "成功", "验证通过！");
    }
    else {
        QMessageBox::critical(this, "失败", "验证失败！");
    }
}