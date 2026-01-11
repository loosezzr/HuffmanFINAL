#ifndef TREEVIEWWIDGET_H
#define TREEVIEWWIDGET_H

#include <QDialog>
#include <QGraphicsView>
#include <QGraphicsScene>
#include "HuffmanEngine.h"

/**
 * 哈夫曼树可视化对话框
 * 使用 QDialog 确保独立窗口显示
 */
class TreeViewWidget : public QDialog {
    Q_OBJECT

public:
    TreeViewWidget(HuffmanNode* root, QWidget *parent = nullptr);

private:
    void drawTree();
    void drawNode(HuffmanNode* node, qreal x, qreal y, qreal hSpacing, int depth);
    int getTreeHeight(HuffmanNode* node);

    QGraphicsView *view;
    QGraphicsScene *scene;
    HuffmanNode *treeRoot;

    static const int NODE_RADIUS = 25;
    static const int VERTICAL_SPACING = 80;
};

#endif // TREEVIEWWIDGET_H
