#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include "HuffmanEngine.h"

/**
 * 主窗口类
 * 实现哈夫曼编解码系统的用户界面
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onImportFile();      // 导入文件
    void onEncode();          // 开始编码
    void onSaveResult();      // 保存结果
    void onDecode();          // 解码验证
    void onShowTree();        // 显示哈夫曼树
    void onImportDecode();    // 导入文件解码

private:
    void setupUI();           // 初始化界面
    void updateCodeTable();   // 更新编码表显示
    void updateStats();       // 更新统计信息

    // UI 控件
    QPlainTextEdit *inputEdit;      // 原始文本输入框
    QPlainTextEdit *outputEdit;     // 编码结果显示框
    QTableWidget *codeTableWidget;  // 编码表显示
    QLabel *statsLabel;             // 统计信息标签

    QPushButton *importBtn;         // 导入按钮
    QPushButton *encodeBtn;         // 编码按钮
    QPushButton *saveBtn;           // 保存按钮
    QPushButton *decodeBtn;         // 解码验证按钮
    QPushButton *showTreeBtn;       // 显示树按钮
    QPushButton *importDecodeBtn;   // 导入文件解码按钮

    // 核心引擎
    HuffmanEngine engine;
    QString encodedResult;          // 保存编码结果
};

#endif // MAINWINDOW_H
