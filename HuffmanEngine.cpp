#include "HuffmanEngine.h"
#include <QQueue>
#include <algorithm>

// ========== 构造与析构 ==========

HuffmanEngine::HuffmanEngine() : root(nullptr) {}

HuffmanEngine::~HuffmanEngine() {
    clear();
}

// ========== 核心功能实现 ==========

/**
 * 统计文本中每个字符的出现频率
 * 遍历文本，使用QMap记录每个字符出现的次数
 */
QMap<QChar, int> HuffmanEngine::countFrequency(const QString& text) {
    QMap<QChar, int> freqMap;
    for (const QChar& ch : text) {
        freqMap[ch]++;  // 自动初始化为0并递增
    }
    return freqMap;
}

/**
 * 根据频率表构建哈夫曼树
 * 使用优先队列（最小堆）算法：
 * 1. 将所有字符创建为叶子节点放入队列
 * 2. 每次取出频率最小的两个节点合并
 * 3. 重复直到只剩一个节点（根节点）
 */
void HuffmanEngine::buildTree(const QMap<QChar, int>& freqMap) {
    // 清空之前的树
    clear();
    
    if (freqMap.isEmpty()) return;

    // 创建节点列表
    QVector<HuffmanNode*> nodes;
    for (auto it = freqMap.begin(); it != freqMap.end(); ++it) {
        nodes.append(new HuffmanNode(it.key(), it.value()));
    }

    // 特殊情况：只有一个字符
    if (nodes.size() == 1) {
        root = new HuffmanNode(nodes[0]->frequency, nodes[0], nullptr);
        return;
    }

    // 构建哈夫曼树：每次选取频率最小的两个节点合并
    while (nodes.size() > 1) {
        // 按频率排序（升序）
        std::sort(nodes.begin(), nodes.end(), [](HuffmanNode* a, HuffmanNode* b) {
            return a->frequency < b->frequency;
        });

        // 取出频率最小的两个节点
        HuffmanNode* left = nodes[0];
        HuffmanNode* right = nodes[1];
        nodes.removeFirst();
        nodes.removeFirst();

        // 创建新的内部节点，频率为两个子节点之和
        HuffmanNode* parent = new HuffmanNode(
            left->frequency + right->frequency, left, right
        );

        // 将新节点加入队列
        nodes.append(parent);
    }

    // 最后剩下的节点就是根节点
    root = nodes[0];
}

/**
 * 生成哈夫曼编码表
 * 从根节点开始递归遍历，左走记0，右走记1
 */
QMap<QChar, QString> HuffmanEngine::generateCodeTable() {
    codeTable.clear();
    if (root) {
        generateCodes(root, "");
    }
    return codeTable;
}

/**
 * 递归生成编码的辅助函数
 * 深度优先遍历哈夫曼树，记录路径
 */
void HuffmanEngine::generateCodes(HuffmanNode* node, const QString& code) {
    if (!node) return;

    // 如果是叶子节点，记录编码
    if (node->isLeaf) {
        // 特殊处理：如果只有一个字符，编码为"0"
        codeTable[node->character] = code.isEmpty() ? "0" : code;
        return;
    }

    // 递归处理左子树（路径加'0'）和右子树（路径加'1'）
    generateCodes(node->left, code + "0");
    generateCodes(node->right, code + "1");
}

/**
 * 将文本编码为二进制字符串
 * 查表替换每个字符为对应的编码
 */
QString HuffmanEngine::encode(const QString& text) {
    QString encoded;
    for (const QChar& ch : text) {
        if (codeTable.contains(ch)) {
            encoded += codeTable[ch];
        }
    }
    return encoded;
}

/**
 * 将二进制字符串解码为原始文本
 * 从根节点开始，遇0走左，遇1走右，到叶子节点输出字符
 */
QString HuffmanEngine::decode(const QString& encodedStr) {
    if (!root) return "";

    QString decoded;
    HuffmanNode* current = root;

    for (const QChar& bit : encodedStr) {
        // 根据位值选择左或右子树
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        // 如果到达叶子节点，输出字符并返回根节点
        if (current && current->isLeaf) {
            decoded += current->character;
            current = root;
        }
    }

    return decoded;
}

/**
 * 计算压缩统计信息
 * 原始字节数 = 文本长度（每个字符1字节，ASCII）
 * 编码位数 = 编码字符串长度
 * 压缩比 = 编码位数 / (原始字节数 * 8)
 */
CompressionStats HuffmanEngine::calculateStats(const QString& originalText, const QString& encodedStr) {
    CompressionStats stats;
    stats.originalBytes = originalText.length();      // 原始字节数
    stats.encodedBits = encodedStr.length();          // 编码后的位数
    
    // 计算压缩比（编码位数 / 原始位数）
    int originalBits = stats.originalBytes * 8;       // 原始位数（每字符8位）
    if (originalBits > 0) {
        stats.compressionRatio = (double)stats.encodedBits / originalBits;
    } else {
        stats.compressionRatio = 0;
    }
    
    return stats;
}

/**
 * 清空哈夫曼树和编码表
 */
void HuffmanEngine::clear() {
    deleteTree(root);
    root = nullptr;
    codeTable.clear();
}

/**
 * 递归删除树节点
 * 后序遍历删除，先删子节点再删父节点
 */
void HuffmanEngine::deleteTree(HuffmanNode* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
