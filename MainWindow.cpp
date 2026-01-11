#include "MainWindow.h"
#include "TreeViewWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QHeaderView>
#include <QGroupBox>
#include <QTimer>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    setWindowTitle("哈夫曼编解码系统");
    resize(1100, 750);
    
    QFont globalFont("Microsoft YaHei", 10);
    QApplication::setFont(globalFont);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    QSplitter *splitter = new QSplitter(Qt::Horizontal);

    // ========== 左侧：输入输出区 ==========
    QWidget *leftWidget = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *inputGroup = new QGroupBox("原始文本输入");
    inputGroup->setStyleSheet("QGroupBox { font-weight: bold; padding: 15px; margin-top: 10px; } "
                              "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }");
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->setContentsMargins(10, 20, 10, 10);
    inputEdit = new QPlainTextEdit();
    inputEdit->setPlaceholderText("在此输入西文文本，或点击[导入文件]按钮...");
    inputEdit->setStyleSheet("QPlainTextEdit { border: 1px solid #ccc; border-radius: 5px; padding: 8px; }");
    inputLayout->addWidget(inputEdit);
    leftLayout->addWidget(inputGroup);

    QGroupBox *outputGroup = new QGroupBox("编码结果");
    outputGroup->setStyleSheet("QGroupBox { font-weight: bold; padding: 15px; margin-top: 10px; } "
                               "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }");
    QVBoxLayout *outputLayout = new QVBoxLayout(outputGroup);
    outputLayout->setContentsMargins(10, 20, 10, 10);
    outputEdit = new QPlainTextEdit();
    outputEdit->setReadOnly(true);
    outputEdit->setPlaceholderText("编码结果将显示在这里...");
    outputEdit->setStyleSheet("QPlainTextEdit { background-color: rgb(245, 245, 245); "
                              "border: 1px solid #ccc; border-radius: 5px; padding: 8px; "
                              "font-family: Consolas, monospace; }");
    outputLayout->addWidget(outputEdit);
    leftLayout->addWidget(outputGroup);

    statsLabel = new QLabel("统计信息：等待编码...");
    statsLabel->setStyleSheet("QLabel { padding: 12px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
                              "stop:0 #e8f5e9, stop:1 #e3f2fd); border-radius: 5px; font-size: 12px; }");
    leftLayout->addWidget(statsLabel);

    splitter->addWidget(leftWidget);

    // ========== 右侧：编码表和按钮 ==========
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *tableGroup = new QGroupBox("哈夫曼编码表");
    tableGroup->setStyleSheet("QGroupBox { font-weight: bold; padding: 15px; margin-top: 10px; } "
                              "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    tableLayout->setContentsMargins(10, 20, 10, 10);
    codeTableWidget = new QTableWidget();
    codeTableWidget->setColumnCount(3);
    codeTableWidget->setHorizontalHeaderLabels({"字符", "频率", "编码"});
    codeTableWidget->horizontalHeader()->setStretchLastSection(true);
    codeTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    codeTableWidget->setAlternatingRowColors(true);
    codeTableWidget->setStyleSheet("QTableWidget { border: 1px solid #ccc; border-radius: 5px; } "
                                   "QTableWidget::item:alternate { background-color: #f5f5f5; }");
    tableLayout->addWidget(codeTableWidget);
    rightLayout->addWidget(tableGroup);

    QGroupBox *btnGroup = new QGroupBox("操作");
    btnGroup->setStyleSheet("QGroupBox { font-weight: bold; padding: 15px; margin-top: 10px; } "
                            "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }");
    QVBoxLayout *btnLayout = new QVBoxLayout(btnGroup);
    btnLayout->setContentsMargins(10, 20, 10, 10);
    btnLayout->setSpacing(10);

    // 按钮 - 无图标
    importBtn = new QPushButton("导入文件");
    encodeBtn = new QPushButton("开始编码");
    saveBtn = new QPushButton("保存结果");
    decodeBtn = new QPushButton("验证解码");
    showTreeBtn = new QPushButton("显示哈夫曼树");
    importDecodeBtn = new QPushButton("导入文件解码");

    QString baseBtnStyle = "QPushButton { padding: 10px; font-size: 13px; border-radius: 5px; border: none; }";
    importBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #f0f0f0; } QPushButton:hover { background-color: #e0e0e0; }");
    encodeBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #4CAF50; color: white; } QPushButton:hover { background-color: #45a049; }");
    saveBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #f0f0f0; } QPushButton:hover { background-color: #e0e0e0; }");
    decodeBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #ff9800; color: white; } QPushButton:hover { background-color: #f57c00; }");
    showTreeBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #2196F3; color: white; } QPushButton:hover { background-color: #1976D2; }");
    importDecodeBtn->setStyleSheet(baseBtnStyle + "QPushButton { background-color: #9C27B0; color: white; } QPushButton:hover { background-color: #7B1FA2; }");

    btnLayout->addWidget(importBtn);
    btnLayout->addWidget(encodeBtn);
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(decodeBtn);
    btnLayout->addWidget(showTreeBtn);
    btnLayout->addWidget(importDecodeBtn);
    btnLayout->addStretch();

    rightLayout->addWidget(btnGroup);
    splitter->addWidget(rightWidget);

    splitter->setStretchFactor(0, 7);
    splitter->setStretchFactor(1, 3);
    mainLayout->addWidget(splitter);

    connect(importBtn, &QPushButton::clicked, this, &MainWindow::onImportFile);
    connect(encodeBtn, &QPushButton::clicked, this, &MainWindow::onEncode);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveResult);
    connect(decodeBtn, &QPushButton::clicked, this, &MainWindow::onDecode);
    connect(showTreeBtn, &QPushButton::clicked, this, &MainWindow::onShowTree);
    connect(importDecodeBtn, &QPushButton::clicked, this, &MainWindow::onImportDecode);
}

void MainWindow::onImportFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "打开文本文件", "", "文本文件 (*.txt);;所有文件 (*)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        inputEdit->setPlainText(in.readAll());
        file.close();
    } else {
        QMessageBox::warning(this, "错误", "无法打开文件！");
    }
}

void MainWindow::onEncode() {
    QString text = inputEdit->toPlainText();
    if (text.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先输入或导入文本！");
        return;
    }

    QMap<QChar, int> freqMap = engine.countFrequency(text);
    engine.buildTree(freqMap);
    engine.generateCodeTable();
    encodedResult = engine.encode(text);
    outputEdit->setPlainText(encodedResult);

    updateCodeTable();
    updateStats();

    QString originalStyle = statsLabel->styleSheet();
    statsLabel->setStyleSheet("QLabel { padding: 12px; background-color: #4CAF50; color: white; border-radius: 5px; font-size: 12px; }");
    QTimer::singleShot(500, [this, originalStyle]() {
        statsLabel->setStyleSheet(originalStyle);
    });

    QMessageBox::information(this, "完成", "编码完成！");
}

void MainWindow::updateCodeTable() {
    QMap<QChar, QString> codeTable = engine.getCodeTable();
    QMap<QChar, int> freqMap = engine.countFrequency(inputEdit->toPlainText());

    codeTableWidget->setRowCount(codeTable.size());
    int row = 0;
    for (auto it = codeTable.begin(); it != codeTable.end(); ++it, ++row) {
        QChar ch = it.key();
        QString displayChar = (ch == ' ') ? "[空格]" : (ch == '\n') ? "[换行]" : QString(ch);
        
        codeTableWidget->setItem(row, 0, new QTableWidgetItem(displayChar));
        codeTableWidget->setItem(row, 1, new QTableWidgetItem(QString::number(freqMap[ch])));
        codeTableWidget->setItem(row, 2, new QTableWidgetItem(it.value()));
    }
    codeTableWidget->resizeColumnsToContents();
}

void MainWindow::updateStats() {
    CompressionStats stats = engine.calculateStats(inputEdit->toPlainText(), encodedResult);
    QString info = QString("<span style='color:#1976D2;font-weight:bold;'>原始: %1 字节 (%2 位)</span> | "
                          "编码后: %3 位 | "
                          "<span style='color:#4CAF50;font-weight:bold;'>压缩比: %4%</span>")
        .arg(stats.originalBytes)
        .arg(stats.originalBytes * 8)
        .arg(stats.encodedBits)
        .arg(stats.compressionRatio * 100, 0, 'f', 2);
    statsLabel->setText(info);
}

void MainWindow::onSaveResult() {
    if (encodedResult.isEmpty()) {
        QMessageBox::warning(this, "提示", "没有可保存的编码结果！");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "保存编码结果", "", "文本文件 (*.txt)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << encodedResult;
        file.close();
        QMessageBox::information(this, "成功", "编码结果已保存！");
    } else {
        QMessageBox::warning(this, "错误", "无法保存文件！");
    }
}

void MainWindow::onDecode() {
    if (encodedResult.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先进行编码！");
        return;
    }

    QString decoded = engine.decode(encodedResult);
    QString original = inputEdit->toPlainText();

    if (decoded == original) {
        QMessageBox::information(this, "验证成功", 
            QString("解码验证通过！\n\n原文长度: %1\n解码长度: %2\n内容完全一致！")
            .arg(original.length()).arg(decoded.length()));
    } else {
        QMessageBox::warning(this, "验证失败", 
            QString("解码结果与原文不一致！\n\n原文长度: %1\n解码长度: %2")
            .arg(original.length()).arg(decoded.length()));
    }
}

void MainWindow::onShowTree() {
    if (!engine.getRoot()) {
        QMessageBox::warning(this, "提示", "请先进行编码以生成哈夫曼树！");
        return;
    }

    TreeViewWidget *treeDialog = new TreeViewWidget(engine.getRoot(), nullptr);
    treeDialog->setAttribute(Qt::WA_DeleteOnClose);
    treeDialog->show();
    treeDialog->raise();
    treeDialog->activateWindow();
}

void MainWindow::onImportDecode() {
    // 检查是否已构建哈夫曼树
    if (!engine.getRoot()) {
        QMessageBox::warning(this, "提示", "请先输入文本生成哈夫曼树，或导入哈夫曼规则文件！");
        return;
    }

    QString fileName = QFileDialog::getOpenFileName(this, "选择编码文件", "", "编码文件 (*.txt *.bin);;所有文件 (*)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "错误", "无法打开文件！");
        return;
    }

    QTextStream in(&file);
    QString encodedData = in.readAll().trimmed();
    file.close();

    // 验证数据格式（只包含0和1）
    for (const QChar& ch : encodedData) {
        if (ch != '0' && ch != '1') {
            QMessageBox::warning(this, "格式错误", "文件内容不是有效的哈夫曼编码（应只包含0和1）！");
            return;
        }
    }

    // 解码
    QString decoded = engine.decode(encodedData);
    inputEdit->setPlainText(decoded);

    // 更新状态栏
    statsLabel->setText(QString("解码成功：从文件读取 %1 位数据，解码得到 %2 个字符")
        .arg(encodedData.length()).arg(decoded.length()));

    QString originalStyle = statsLabel->styleSheet();
    statsLabel->setStyleSheet("QLabel { padding: 12px; background-color: #9C27B0; color: white; border-radius: 5px; font-size: 12px; }");
    QTimer::singleShot(800, [this, originalStyle]() {
        statsLabel->setStyleSheet(originalStyle);
    });
}
