#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox> 

#include "gongju.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void on_generate_keys();
    void on_sign_file();
    void on_verify_file();

private:
    QTabWidget* tabWidget;

   
    QComboBox* combo_alg_select;

   
    QLineEdit* dirEdit1;

   
    QLineEdit* fileEdit2;
    QLineEdit* keyEdit2;
    QLineEdit* outEdit2;

  
    QLineEdit* fileEdit3;
    QLineEdit* keyEdit3;
    QLineEdit* sigEdit3;
};

#endif 