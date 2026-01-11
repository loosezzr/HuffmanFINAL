#include "TreeViewWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QWheelEvent>
#include <QPen>
#include <QBrush>
#include <QSlider>
#include <QLabel>
#include <QPushButton>

/**
 * 支持缩放的 GraphicsView
 */
class ZoomableView : public QGraphicsView {
public:
    ZoomableView(QWidget *parent = nullptr) : QGraphicsView(parent) {
        setDragMode(QGraphicsView::ScrollHandDrag);
        setRenderHint(QPainter::Antialiasing);
    }

protected:
    void wheelEvent(QWheelEvent *event) override {
        double factor = (event->angleDelta().y() > 0) ? 1.15 : 0.85;
        scale(factor, factor);
    }
};

TreeViewWidget::TreeViewWidget(HuffmanNode* root, QWidget *parent)
    : QDialog(parent), treeRoot(root) {
    // 设置为独立窗口
    setWindowTitle("哈夫曼树可视化");
    setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint | Qt::WindowMinMaxButtonsHint);
    resize(800, 600);
    setModal(false);

    QVBoxLayout *layout = new QVBoxLayout(this);

    // 缩放控制栏
    QHBoxLayout *controlLayout = new QHBoxLayout();
    QLabel *zoomLabel = new QLabel("缩放:");
    QSlider *zoomSlider = new QSlider(Qt::Horizontal);
    zoomSlider->setRange(10, 200);
    zoomSlider->setValue(100);
    zoomSlider->setFixedWidth(150);
    
    QPushButton *closeBtn = new QPushButton("关闭窗口");
    closeBtn->setStyleSheet("QPushButton { padding: 5px 15px; }");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);

    controlLayout->addWidget(zoomLabel);
    controlLayout->addWidget(zoomSlider);
    controlLayout->addStretch();
    controlLayout->addWidget(closeBtn);
    layout->addLayout(controlLayout);

    // 创建场景和视图
    scene = new QGraphicsScene(this);
    view = new ZoomableView(this);
    view->setScene(scene);
    view->setBackgroundBrush(QBrush(QColor(250, 250, 250)));
    layout->addWidget(view);

    // 连接缩放滑块
    connect(zoomSlider, &QSlider::valueChanged, [this](int value) {
        view->resetTransform();
        double scale = value / 100.0;
        view->scale(scale, scale);
    });

    // 绘制树
    drawTree();
}

void TreeViewWidget::drawTree() {
    if (!treeRoot) return;

    scene->clear();
    int height = getTreeHeight(treeRoot);
    qreal initialSpacing = qPow(2, height) * NODE_RADIUS;
    
    drawNode(treeRoot, 0, 0, initialSpacing, 0);
    view->fitInView(scene->sceneRect().adjusted(-50, -50, 50, 50), Qt::KeepAspectRatio);
}

void TreeViewWidget::drawNode(HuffmanNode* node, qreal x, qreal y, qreal hSpacing, int depth) {
    if (!node) return;

    QBrush brush(node->isLeaf ? QColor("#4CAF50") : QColor("#2196F3"));
    QPen pen(Qt::black, 2);
    
    scene->addEllipse(x - NODE_RADIUS, y - NODE_RADIUS, NODE_RADIUS * 2, NODE_RADIUS * 2, pen, brush);

    QString text;
    if (node->isLeaf) {
        QChar ch = node->character;
        if (ch == ' ') text = "SP";
        else if (ch == '\n') text = "\\n";
        else text = QString(ch);
    } else {
        text = QString::number(node->frequency);
    }

    QGraphicsTextItem *textItem = scene->addText(text);
    textItem->setDefaultTextColor(Qt::white);
    QRectF textRect = textItem->boundingRect();
    textItem->setPos(x - textRect.width()/2, y - textRect.height()/2);

    qreal childY = y + VERTICAL_SPACING;
    qreal childSpacing = hSpacing / 2;

    if (node->left) {
        qreal leftX = x - childSpacing;
        scene->addLine(x, y + NODE_RADIUS, leftX, childY - NODE_RADIUS, QPen(Qt::black, 2));
        QGraphicsTextItem *label = scene->addText("0");
        label->setPos((x + leftX)/2 - 15, (y + childY)/2 - 15);
        label->setDefaultTextColor(Qt::red);
        drawNode(node->left, leftX, childY, childSpacing, depth + 1);
    }

    if (node->right) {
        qreal rightX = x + childSpacing;
        scene->addLine(x, y + NODE_RADIUS, rightX, childY - NODE_RADIUS, QPen(Qt::black, 2));
        QGraphicsTextItem *label = scene->addText("1");
        label->setPos((x + rightX)/2 + 5, (y + childY)/2 - 15);
        label->setDefaultTextColor(Qt::blue);
        drawNode(node->right, rightX, childY, childSpacing, depth + 1);
    }
}

int TreeViewWidget::getTreeHeight(HuffmanNode* node) {
    if (!node) return 0;
    return 1 + qMax(getTreeHeight(node->left), getTreeHeight(node->right));
}
