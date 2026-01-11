#ifndef HUFFMANENGINE_H
#define HUFFMANENGINE_H

#include <QString>
#include <QMap>
#include <QVector>
#include <memory>

/**
 * 哈夫曼树节点结构体
 * 存储字符、频率和左右孩子指针
 */
struct HuffmanNode {
    QChar character;           // 存储的字符（叶子节点有效）
    int frequency;             // 字符出现频率
    HuffmanNode* left;         // 左孩子指针
    HuffmanNode* right;        // 右孩子指针
    bool isLeaf;               // 是否为叶子节点

    // 构造函数：创建叶子节点
    HuffmanNode(QChar ch, int freq)
        : character(ch), frequency(freq), left(nullptr), right(nullptr), isLeaf(true) {}

    // 构造函数：创建内部节点
    HuffmanNode(int freq, HuffmanNode* l, HuffmanNode* r)
        : character('\0'), frequency(freq), left(l), right(r), isLeaf(false) {}
};

/**
 * 编码统计结果结构体
 * 用于存储压缩性能数据
 */
struct CompressionStats {
    int originalBytes;         // 原始字节数
    int encodedBits;           // 编码后的总位数
    double compressionRatio;   // 压缩比
};

/**
 * 哈夫曼编解码引擎类
 * 实现哈夫曼编码的核心算法
 */
class HuffmanEngine {
public:
    HuffmanEngine();
    ~HuffmanEngine();

    // ========== 核心功能 ==========
    
    /**
     * 统计文本中每个字符的出现频率
     * @param text 输入的西文文本
     * @return 字符频率映射表
     */
    QMap<QChar, int> countFrequency(const QString& text);

    /**
     * 根据频率表构建哈夫曼树
     * @param freqMap 字符频率映射表
     */
    void buildTree(const QMap<QChar, int>& freqMap);

    /**
     * 生成哈夫曼编码表
     * @return 字符到编码的映射表
     */
    QMap<QChar, QString> generateCodeTable();

    /**
     * 将文本编码为二进制字符串
     * @param text 原始文本
     * @return 编码后的二进制字符串
     */
    QString encode(const QString& text);

    /**
     * 将二进制字符串解码为原始文本
     * @param encodedStr 编码后的二进制字符串
     * @return 解码后的文本
     */
    QString decode(const QString& encodedStr);

    /**
     * 计算压缩统计信息
     * @param originalText 原始文本
     * @param encodedStr 编码后的字符串
     * @return 压缩统计结果
     */
    CompressionStats calculateStats(const QString& originalText, const QString& encodedStr);

    // ========== 访问器 ==========
    
    /**
     * 获取哈夫曼树根节点
     */
    HuffmanNode* getRoot() const { return root; }

    /**
     * 获取编码表
     */
    QMap<QChar, QString> getCodeTable() const { return codeTable; }

    /**
     * 清空当前树和编码表
     */
    void clear();

private:
    HuffmanNode* root;                    // 哈夫曼树根节点
    QMap<QChar, QString> codeTable;       // 编码表

    /**
     * 递归生成编码（辅助函数）
     * @param node 当前节点
     * @param code 当前路径编码
     */
    void generateCodes(HuffmanNode* node, const QString& code);

    /**
     * 递归删除树节点（辅助函数）
     * @param node 要删除的节点
     */
    void deleteTree(HuffmanNode* node);
};

#endif // HUFFMANENGINE_H
